// One isolated process per test session. No game SDK headers in this TU.
#include <bit>
#ifdef Z64_STREAM
#include <iostream>
#include <unistd.h>
#endif
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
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

bool submit(std::vector<uint8_t>& ram, std::vector<uint8_t>& expected, unsigned commandBytes, unsigned voiceBytes = 0,
            unsigned active = 0, bool tap = false, bool filter = false, bool room = false, bool half = false) {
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
        if (room) {
            // The second ring is read-only to the RSP in half-rate mode.
            unsigned writable = half ? 48 * 64 * 4 : ROOM_BYTES;
            std::memcpy(expected.data() + ROOM_BASE, ram.data() + ROOM_BASE, writable);
            if (half) {
                std::memcpy(expected.data() + ROOM_STAGE, ram.data() + ROOM_STAGE, ROOM_STAGE_BYTES);
                std::memcpy(expected.data() + ROOM_RESAMPLE, ram.data() + ROOM_RESAMPLE, ROOM_RESAMPLE_BYTES);
            }
            std::memcpy(expected.data() + ROOM_HISTORY, ram.data() + ROOM_HISTORY, 128);
        }
        // Persistent histories, active ring buffers and this task's PCM are writable.
        for (unsigned i = 0; i < VOICES; ++i) {
            if (!(active & (1u << i))) continue;
            unsigned addr = VOICE_STATE + 64*i;
            std::memcpy(expected.data() + addr, ram.data() + addr, 64);
            if (filter) {
                unsigned history = VOICE_HISTORY + 64*i;
                std::memcpy(expected.data() + history, ram.data() + history, 64);
            }
        }
        if (tap) std::memcpy(expected.data() + VOICE_TAP, ram.data() + VOICE_TAP, 256);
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
#ifdef Z64_STREAM
    // Keep diagnostics (including C sequence traces) off the PCM pipe.
    const bool live = !std::strcmp(path, "--live");
    if ((!live && std::strcmp(path, "--stream")) || std::strcmp(output, "s16le")) return false;
    int audio = dup(STDOUT_FILENO);
    if (audio < 0 || dup2(STDERR_FILENO, STDOUT_FILENO) < 0) return false;
    std::istream& in = std::cin;
    in.tie(nullptr);
#else
    const bool live = false;
    std::ifstream in(path, std::ios::binary);
    std::ofstream out(output, std::ios::binary);
#endif
    auto read = [&](auto& value) {
        return bool(in.read(reinterpret_cast<char*>(&value), sizeof(value)));
    };
    static_assert(sizeof(VoiceEvent) == 88 && VOICE_DATA + ASSET_SLOTS * VOICE_STRIDE <= ramSize);
    uint32_t length, remaining, tap;
    if (!read(length) || !read(remaining) || !read(tap) || length > 384000 ||
        !remaining || remaining > 256 || tap > 29) return false;
    static_assert(sizeof(Expression) == 344 && sizeof(VoiceTrace) == 40);
#ifdef Z64_STREAM
    if (tap != 29) return false;
#endif
    bool sequence = tap >= 8;
    unsigned test = tap - 8;
    if (sequence) {
        if ((test == 21 ? remaining > ASSET_SLOTS : remaining != 1) || !length) return false;
        tap = 0;
    }
    bool extended = tap & 2, tracing = tap & 4;
    tap &= 1;
    std::ofstream trace;
    if (tracing) trace.open(std::string(output) + ".trace", std::ios::binary);
    static_assert(VOICE_DATA + ASSET_SLOTS * VOICE_STRIDE <= ROOM_BASE && ROOM_RESAMPLE + ROOM_RESAMPLE_BYTES <= ramSize);
    bool lifecycle = false;
    unsigned taskFrames = 544;
    uint32_t room = 0;
    unsigned quietTasks = 0, lowTasks = 0;
    if (sequence && test == 21) {
        uint32_t seed, stopTask;
        if (!read(seed) || !read(stopTask)) return false;
        lifecycle = (stopTask & 0x80000000u) != 0;
        if (!read(room)) return false;
        unsigned spec = room >> 10, mode = (room >> 8) & 3;
        if (mode > 2 || spec >= 18 || (!mode && (room & 127))) return false;
        if (room & 128) {
            uint32_t profile;
            if (!lifecycle || !read(profile) || !profile || SequenceGameplay(profile) < 0) return false;
            room &= ~128u;
        }
        if (spec == 16) taskFrames = 368;
        SequenceSeed(seed, stopTask & 0x7fffffffu, room);
        if (!mode) room = 0; // Dry still carries the spec for timing.
        if (room) {
            uint8_t coeffs[16]{};
            RoomCoefficients(coeffs);
            put(ram.data(), ROOM_FILTER, coeffs, sizeof(coeffs));
        }
    }
    if (sequence && length % taskFrames) return false;
    if (live) {
        if (!lifecycle || length != taskFrames) return false;
        SequenceCompactTrace();
    }
    VoiceEvent event{};
    if (!read(event) || (sequence && event.start != 0)) return false;
    if (sequence && test == 21) {
        uint8_t wave[WAVE_BYTES];
        WaveBank(wave);
        put(ram.data(), VOICE_WAVE, wave, sizeof(wave));
    }
    unsigned asset = 0;
    auto expected = ram;
    uint64_t total = 0;
    const unsigned requested = length;
    for (unsigned tick = 0; live || total < 384000 || (room && total < length); ++tick) {
        unsigned frames = sequence ? taskFrames : tick % 3 == 0 ? 176 : 184;
        while (remaining && event.start == tick) {
            Expression expression{};
            if (extended && !read(expression)) return false;
            short alternate[17]{};
            if (sequence && test == 13 && !read(alternate)) return false;
            int i;
            if (sequence && test == 21) {
                uint8_t zone[4];
                if (!read(zone)) return false;
                i = SequenceAsset(&event, asset++, zone);
                if (remaining == 1 && SequenceStart(&event, test, alternate) < 0) return false;
            } else {
                i = sequence ? SequenceStart(&event, test, alternate) : VoiceStart(&event, &expression);
            }
            if (i < 0) {
                std::fprintf(stderr, "Invalid voice or no free slot at tick %u\n", tick);
                return false;
            }
            unsigned coeff = event.predictors * 32;
            std::vector<uint8_t> data(event.size + coeff + 32);
            if (!in.read(reinterpret_cast<char*>(data.data()), data.size())) return false;
            for (auto mem : {ram.data(), expected.data()}) {
                unsigned addr = VOICE_DATA + i * VOICE_STRIDE;
                put(mem, addr, data.data(), event.size);
                uint8_t zeros[64]{};
                put(mem, addr + event.size, zeros, 64);
                put(mem, VOICE_BOOK + 256*i, data.data() + event.size, coeff);
                put(mem, VOICE_LOOP + 32*i, data.data() + event.size + coeff, 32);
                put(mem, VOICE_STATE + 64*i, zeros, 64);
                if (sequence && test >= 15) {
                    uint8_t identity[16]{0, 0, 0, 0, 0, 0, 127, 255};
                    put(mem, VOICE_FILTER, identity, 16);
                    for (unsigned j = 0; j < VOICES; j++) put(mem, VOICE_HISTORY + j*64, zeros, 64);
                }
            }
            if (--remaining && !read(event)) return false;
            if (remaining && sequence && event.start != 0) return false;
        }
        if (live) {
            char command;
            if (!read(command) || (command != 'N' && command != 'S')) return false;
            if (command == 'S') SequenceStopAt(tick + 1);
        }
        unsigned active;
        uint8_t bytes[VOICE_LIST_SIZE];
        bool half = room && RoomExchange(ram.data(), 0);
        int count = sequence ? SequenceUpdate(bytes, &active) : VoiceTick(bytes, frames, tick, &active, tap);
        if (!count) {
            std::fprintf(stderr, "Voice failure at tick %u. Check effective rate [0.125, 2).\n", tick);
            return false;
        }
        if (tracing) {
            for (unsigned i = 0; i < VOICES; ++i) {
                if (!(active & (1u << i))) continue;
                unsigned position[] = {tick, unsigned(total), i};
                trace.write(reinterpret_cast<char*>(position), sizeof(position));
                trace.write(reinterpret_cast<char*>(&voiceTrace[i]), sizeof(VoiceTrace));
            }
        }
        if (!length && !active && !remaining) break;
        if (half) {
            RoomExchange(ram.data(), 1);
            RoomExchange(expected.data(), 1);
        }
        put(ram.data(), list, bytes, count);
        put(expected.data(), list, bytes, count);
        std::memset(dmem, 0, 4096);
        if (!submit(ram, expected, count, frames * 4, active, tap, sequence && test >= 15, room != 0, half)) return false;
        unsigned n = !live && length && total + frames > length ? unsigned(length - total) : frames;
        unsigned address = tap ? VOICE_TAP : VOICE_PCM;
        unsigned size = tap ? n * 5 / 4 : n * 4;
        total += n;
        // Fixed regression fixtures retain their full requested length.
        bool endAtFloor = false, finished = false;
        if (lifecycle && !active && SequenceFinished()) {
            bool silent = true;
            for (unsigned j = 0; j < size; ++j) silent &= ram[address + j] == 0;
            // A quiet task can be a gap between reflections.
            if (room) {
                for (unsigned j = 0; j < ROOM_BYTES; ++j) silent &= ram[ROOM_BASE + j] == 0;
            }
            // Crossfeed can sustain a limit cycle of one count at full rate,
            // two with resampling. Observe over two returns after source end.
            unsigned spec = room >> 10;
            if (half) silent = false; // Include staging latency in the quiet interval.
            if (!silent && (half || (spec >= 3 && spec <= 6))) {
                int floor = half ? 2 : 1;
                bool atFloor = true, atLowFloor = true;
                for (unsigned j = 0; j < size; j += 2) {
                    int16_t sample;
                    std::memcpy(&sample, ram.data() + address + j, 2);
                    if (sample < -floor || sample > floor) atFloor = false;
                    if (sample < -5 || sample > 5) { atLowFloor = false; break; }
                }
                quietTasks = atFloor ? quietTasks + 1 : 0;
                // Some full-rate crossfeed tails settle at up to five PCM
                // counts. Require sustained low output after source end.
                lowTasks = !half && atLowFloor ? lowTasks + 1 : 0;
                endAtFloor = quietTasks >= (half ? 24u : 16u) || lowTasks >= 60u;
            }
            if (silent || endAtFloor) {
                std::printf("finished,%llu\n", static_cast<unsigned long long>(total));
                finished = true;
                if (!live) length = unsigned(total);
            } else if (!live && room && total == requested) {
                // A finished source with a long return must not trigger the
                // four-second stop replay used for still-running sequences.
                length += requested;
            }
        } else {
            quietTasks = lowTasks = 0;
        }
#ifdef Z64_STREAM
        uint8_t block[1 + 544 * 4];
        unsigned prefix = live ? 1 : 0;
        if (size + prefix > sizeof(block)) return false;
        if (live) block[0] = finished ? 1 : 0;
        for (unsigned i = 0; i < size; ++i)
            block[prefix + i] = endAtFloor ? 0 : ram[(address + i) ^ 2];
        for (unsigned done = 0; done < size + prefix;) {
            auto nbytes = write(audio, block + done, size + prefix - done);
            if (nbytes <= 0) return false;
            done += unsigned(nbytes);
        }
#else
        for (unsigned i = 0; i < size; ++i)
            out.put(endAtFloor ? 0 : char(ram[(address + i) ^ 3]));
#endif
        if (live ? finished : total == length) break;
    }
#ifdef Z64_STREAM
    if (close(audio) != 0) return false;
#else
    out.close();
    if (!out) return false;
#endif
    if (tracing) trace.close();
    return (!tracing || bool(trace)) && !remaining && (live || (in.peek() == EOF && (length ? total == length : total < 384000)));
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
    bool small = header[0] & 128;
    unsigned stride = small ? 5 : 9;
    unsigned batch = header[0] & 127, predictors = header[1], blocks = 0;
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
        if (!read(input, n * stride) || !read(pcm, size)) return false;
        for (unsigned i = 0; i < n; ++i) {
            if ((input[i * stride] & 15) >= predictors || input[i * stride] >> 4 > (small ? 14 : 12)) return false;
        }
        Z64_BuildDecode(commands, n, predictors * 32, pos == 0, small);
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
