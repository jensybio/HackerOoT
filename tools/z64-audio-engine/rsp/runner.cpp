// One isolated process per test session. No game SDK headers in this TU.
#include <bit>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>
#include "librecomp/rsp.hpp"
#include "task.h"
#include "reference.hpp"
#include "assets.hpp"
#include "voice.h"

extern RspUcodeFunc aspMain;
static_assert(std::endian::native == std::endian::little);
static_assert(sizeof(OSTask) == 64 && offsetof(OSTask_s, data_ptr) == 0x30);

namespace {
constexpr unsigned text = 0x1000, data = 0x2000, list = 0x4000;
constexpr unsigned textSize = 0xFB0, dataSize = 0x2E0;
constexpr unsigned ramSize = 8 * 1024 * 1024;
static_assert(Z64_DMEM + Z64_LENGTH <= 0xFC0);
static_assert(Z64_OUTPUT + Z64_LENGTH <= ramSize);

RspExitReason result;
RspExitReason dispatch(uint8_t* ram, uint32_t address) {
    result = aspMain(ram, address);
    if (result != RspExitReason::Broke) std::fprintf(stderr, "aspMain exit %d (Broke=%d)\n", int(result), int(RspExitReason::Broke));
    return result;
}

RspUcodeFunc* selectAudio(const OSTask* task) {
    return task->t.type == 2 ? dispatch : nullptr;
}

// librecomp stores each big-endian word in little-endian host order.
void put(uint8_t* ram, unsigned addr, const uint8_t* src, unsigned count) {
    for (unsigned i = 0; i < count; ++i) ram[(addr + i) ^ 3] = src[i];
}

bool readAsset(uint8_t* ram, unsigned addr, const char* path, unsigned size) {
    std::ifstream file(path, std::ios::binary);
    std::vector<uint8_t> bytes(size);
    if (!file.read(reinterpret_cast<char*>(bytes.data()), size) || file.peek() != EOF) {
        std::fprintf(stderr, "Expected %u bytes in %s\n", size, path);
        return false;
    }
    put(ram, addr, bytes.data(), size);
    return true;
}

bool submit(std::vector<uint8_t>& ram, std::vector<uint8_t>& expected, unsigned commandBytes, unsigned voiceBytes = 0) {
    OSTask task{};
    task.t.type = 2;
    task.t.ucode_boot = task.t.ucode = text;
    task.t.ucode_boot_size = task.t.ucode_size = 0x1000;
    task.t.ucode_data = data;
    task.t.ucode_data_size = dataSize - 1;
    task.t.data_ptr = list;
    task.t.data_size = commandBytes;
    result = RspExitReason::Invalid;
    if (!recomp::rsp::run_task(ram.data(), &task) || result != RspExitReason::Broke) return false;
    if (voiceBytes) {
        // Only the two persistent histories and this tick’s PCM are writable.
        std::memcpy(expected.data() + VOICE_STATE, ram.data() + VOICE_STATE, 64);
        std::memcpy(expected.data() + VOICE_PCM, ram.data() + VOICE_PCM, voiceBytes);
    }
    if (ram == expected) return true;
    for (unsigned i = 0; i < ram.size(); ++i) {
        if (ram[i ^ 3] != expected[i ^ 3]) {
            std::fprintf(stderr, "RDRAM 0x%08X expected %02X got %02X\n", i,
                         unsigned(expected[i ^ 3]), unsigned(ram[i ^ 3]));
            return false;
        }
    }
    return false;
}

bool run(const std::vector<uint8_t>& baseline, bool pattern) {
    auto ram = baseline;
    std::memset(dmem, 0, 4096);
    uint8_t commands[Z64_COMMAND_BYTES];
    Z64_BuildTaskCommands(commands);
    put(ram.data(), list, commands, sizeof(commands));
    for (unsigned i = 0; i < Z64_LENGTH; ++i) {
        ram[(Z64_INPUT + i) ^ 3] = pattern ? (i * 37 + 13) % 251 + 1 : 0xAA;
    }
    auto expected = ram;
    for (unsigned i = 0; i < Z64_LENGTH; ++i) {
        bool clear = i >= Z64_EDGE && i < Z64_EDGE + Z64_CLEAR;
        expected[(Z64_OUTPUT + i) ^ 3] = clear ? 0 : ram[(Z64_INPUT + i) ^ 3];
    }

    if (!submit(ram, expected, sizeof(commands))) return false;
    std::printf("[PASS] %s: 32 preserved / 288 cleared / 32 preserved, other RAM unchanged\n",
                pattern ? "pattern" : "uniform");
    return true;
}

#ifndef Z64_FIXTURE
// Private test stream: coefficient bytes, compressed blocks, independent PCM oracle.
#ifdef Z64_VOICE
bool voiceRun(std::vector<uint8_t>& ram, const char* path, const char* output) {
    std::ifstream in(path, std::ios::binary);
    std::ofstream out(output, std::ios::binary);
    // Private little-endian host header, then big-endian RSP data.
    uint32_t size, predictors, end, pan;
    float rate, volume;
    auto read = [&](auto& value) {
        return bool(in.read(reinterpret_cast<char*>(&value), sizeof(value)));
    };
    if (!read(size) || !read(predictors) || !read(end) || !read(pan) ||
        !read(rate) || !read(volume)) return false;
    int pitch = VoiceStart(size, predictors, end, rate, volume, pan);
    if (!pitch) return false;
    std::vector<uint8_t> data(size + predictors * 32);
    if (!in.read(reinterpret_cast<char*>(data.data()), data.size()) || in.peek() != EOF) return false;
    put(ram.data(), VOICE_DATA, data.data(), size);
    put(ram.data(), VOICE_BOOK, data.data() + size, predictors * 32);
    auto expected = ram;
    // NTSC target 544 frames per update, 176 nominal and 184 maximum.
    unsigned total = 0;
    for (unsigned tick = 0; total < 32000 * 12; ++tick) {
        unsigned frames = tick % 3 == 0 ? 176 : 184;
        int finished = 0;
        uint8_t bytes[VOICE_LIST_SIZE];
        int count = VoiceTick(bytes, frames, &finished);
        if (!count) return false;
        put(ram.data(), list, bytes, count);
        put(expected.data(), list, bytes, count);
        std::memset(dmem, 0, 4096);
        if (!submit(ram, expected, count, frames * 4)) return false;
        for (unsigned i = 0; i < frames * 4; ++i) out.put(char(ram[(VOICE_PCM + i) ^ 3]));
        total += frames;
        if (finished) {
            std::printf("Pitch 0x%04X, %u ticks, %u stereo frames\n", pitch, tick + 1, total);
            out.close();
            return bool(out);
        }
    }
    return false;
}
#endif

bool decode(std::vector<uint8_t>& ram, const char* path, const char* output) {
    std::ifstream in(path, std::ios::binary);
    std::ofstream out(output, std::ios::binary);
    auto read = [&](uint8_t* dest, unsigned size) {
        return bool(in.read(reinterpret_cast<char*>(dest), size));
    };
    uint8_t header[6], book[256];
    if (!read(header, 6)) return false;
    unsigned batch = header[0], predictors = header[1], blocks = 0;
    for (int i = 2; i < 6; ++i) blocks = blocks * 256 + header[i];
    if (!batch || batch > 32 || !predictors || predictors > 8 || !blocks ||
        blocks > 262144 || !read(book, predictors * 32)) return false;
    put(ram.data(), Z64_BOOK, book, predictors * 32);
    std::memset(ram.data() + Z64_HISTORY, 0x55, 32);
    auto expected = ram;
    for (unsigned pos = 0; pos < blocks; pos += batch) {
        unsigned n = blocks - pos < batch ? blocks - pos : batch;
        unsigned size = n * 32;
        uint8_t input[288]{}, commands[40], pcm[1024];
        if (!read(input, n * 9) || !read(pcm, size)) return false;
        for (unsigned i = 0; i < n; ++i) {
            if ((input[i * 9] & 15) >= predictors || input[i * 9] >> 4 > 12) return false;
        }
        Z64_BuildDecode(commands, n, predictors * 32, pos == 0);
        for (auto mem : {ram.data(), expected.data()}) {
            put(mem, list, commands, sizeof(commands));
            put(mem, Z64_INPUT, input, sizeof(input));
            std::memset(mem + Z64_OUTPUT, 0x55, Z64_WINDOW);
        }
        put(expected.data(), Z64_OUTPUT, pcm, size);
        put(expected.data(), Z64_HISTORY, pcm + size - 32, 32);
        std::memset(dmem, 0, 4096);
        if (!submit(ram, expected, sizeof(commands))) {
            std::fprintf(stderr, "ADPCM mismatch at batch starting block %u\n", pos);
            return false;
        }
        for (unsigned i = 0; i < size; ++i) out.put(char(ram[(Z64_OUTPUT + i) ^ 3]));
    }
    out.close();
    return bool(out) && in.peek() == EOF;
}

bool transfer(std::vector<uint8_t>& ram, const char* path) {
    static_assert(assets::base >= Z64_OUTPUT + Z64_WINDOW);
    static_assert(Z64_DMEM + Z64_WINDOW <= 0xFC0);
    if (!assets::checkArena()) return false;
    std::ifstream input(path, std::ios::binary);
    uint8_t header[16];
    if (!input.read(reinterpret_cast<char*>(header), 16) || std::memcmp(header, "Z64A", 4)) return false;
    assets::Arena arena(ramSize);
    assets::Region regions[3];
    std::vector<uint8_t> parts[3];
    const char* names[] = {"sample", "book", "loop"};
    for (unsigned i = 0; i < 3; ++i) {
        unsigned length = 0;
        for (unsigned j = 0; j < 4; ++j) length = (length << 8) | header[4 + i * 4 + j];
        auto& r = regions[i];
        if (!arena.allocate(length, r)) return false;
        parts[i].resize(r.padded);
        if (!input.read(reinterpret_cast<char*>(parts[i].data()), length)) return false;
        put(ram.data(), r.address, parts[i].data(), r.padded);
    }
    if (input.peek() != EOF) return false;
    std::memset(dmem, 0, 4096);
    for (unsigned i = 0; i < 3; ++i) {
        auto r = regions[i];
        for (unsigned pos = 0; pos < r.padded; pos += Z64_WINDOW) {
            unsigned size = r.padded - pos;
            if (size > Z64_WINDOW) size = Z64_WINDOW;
            uint8_t commands[16];
            Z64_BuildTransfer(commands, r.address + pos, size);
            put(ram.data(), list, commands, sizeof(commands));
            std::memset(ram.data() + Z64_OUTPUT, 0x55, Z64_WINDOW);
            auto expected = ram;
            put(expected.data(), Z64_OUTPUT, parts[i].data() + pos, size);
            if (!submit(ram, expected, sizeof(commands))) return false;
        }
        std::printf("[PASS] RSP %s at 0x%06X, %u bytes (%u aligned)\n",
                    names[i], r.address, r.length, r.padded);
    }
    return true;
}

bool verify(std::vector<uint8_t>& ram) {
    struct Case { const char* name; Operation op; int parameter; };
    const Case cases[] = {
        {"DMEMMove", MOVE, 32}, {"DMEMMove", MOVE, 192},
        {"Duplicate", DUPLICATE, 1}, {"Duplicate", DUPLICATE, 3},
        {"Stereo interleave", INTERLEAVE, 0}, {"Saturating addition", ADD, 0},
        {"Mix", MIX, 0}, {"Mix", MIX, 8192}, {"Mix", MIX, 16384},
        {"Mix", MIX, 24576}, {"Mix", MIX, 32767}, {"Mix", MIX, -16384},
        {"Mix", MIX, -32768}, {"Stereo pipeline", PIPELINE, 16384}
    };
    for (int pass = 0; pass < 3; ++pass) {
        if (pass != 1) std::memset(dmem, 0, 4096);
        for (auto test : cases) {
            reference::Window input{};
            auto output = reference::prepare(input, test.op, test.parameter);
            uint8_t bytes[Z64_MAX_COMMANDS * 8];
            unsigned count = Z64_BuildVerification(bytes, test.op, test.parameter);
            put(ram.data(), list, bytes, count);
            put(ram.data(), Z64_INPUT, input.data(), input.size());
            std::memset(ram.data() + Z64_OUTPUT, 0x55, Z64_WINDOW);
            auto expected = ram;
            put(expected.data(), Z64_OUTPUT, output.data(), output.size());
            if (!submit(ram, expected, count)) {
                std::fprintf(stderr, "[FAIL] %s parameter=%d pass=%d\n", test.name, test.parameter, pass+1);
                return false;
            }
            if (pass == 0) std::printf("[PASS] %s (%d)\n", test.name, test.parameter);
        }
    }
    std::puts("[PASS] Repeated tasks and explicit DMEM reset");
    return true;
}
#endif

}

int main(int argc, char** argv) {
    // DMA masks addresses to 24 bits. Back the full range plus one DMEM
    // transfer, checking the unused region as a guard around 8 MiB RDRAM.
    std::vector<uint8_t> ram((1u << 24) + 4096, 0xCD);
    std::memset(ram.data(), 0, ramSize);
    std::memset(ram.data() + Z64_OUTPUT, 0x55, Z64_LENGTH);
    if ((argc != 3 && argc != 4 && argc != 5) || !readAsset(ram.data(), text, argv[1], textSize)
                  || !readAsset(ram.data(), data, argv[2], dataSize)) return 2;
    recomp::rsp::constants_init();
    recomp::rsp::set_callbacks({selectAudio});
#ifndef Z64_FIXTURE
#ifdef Z64_VOICE
    if (argc == 5) {
        if (voiceRun(ram, argv[3], argv[4])) return 0;
        std::fprintf(stderr, "Voice task failed. Check input, address mapping and 12-second limit.\n");
        return 1;
    }
#endif
    if (argc == 5) return decode(ram, argv[3], argv[4]) ? 0 : 1;
    if (argc == 4) return transfer(ram, argv[3]) ? 0 : 1;
#endif
    if (!run(ram, false) || !run(ram, true)) return 1;
#ifdef Z64_FIXTURE
    return 0;
#else
    return verify(ram) ? 0 : 1;
#endif
}
