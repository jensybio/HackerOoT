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

bool submit(std::vector<uint8_t>& ram, const std::vector<uint8_t>& expected, unsigned commandBytes) {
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
    if (argc != 3 || !readAsset(ram.data(), text, argv[1], textSize)
                  || !readAsset(ram.data(), data, argv[2], dataSize)) return 2;
    recomp::rsp::constants_init();
    recomp::rsp::set_callbacks({selectAudio});
    if (!run(ram, false) || !run(ram, true)) return 1;
#ifdef Z64_FIXTURE
    return 0;
#else
    return verify(ram) ? 0 : 1;
#endif
}
