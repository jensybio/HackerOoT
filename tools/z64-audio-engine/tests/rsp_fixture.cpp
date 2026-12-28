// Host harness self-test only. Never linked with generated aspMain.cpp.
#include "librecomp/rsp.hpp"
#include "librecomp/rsp_vu_impl.hpp"
#include "task.h"

RspExitReason aspMain(uint8_t* rdram, uint32_t) {
    RSP rsp{};
    uint32_t list = RSP_MEM_W_LOAD(0, 0xFF0);
    assert(RSP_MEM_W_LOAD(0, 0xFF4) == 24);
    assert(RSP_MEM_BU(0, 0) == 0xA1 && RSP_MEM_BU(0, 1) == 0xB2);
    dma_rdram_to_dmem(rdram, 0x320, list, 23);
    const uint32_t words[] = {0x14160580, 0x5000, 0x020005A0, 288, 0x15160580, 0x6000};
    for (unsigned i = 0; i < 6; i++) assert(RSP_MEM_W_LOAD(i * 4, 0x320) == words[i]);
    dma_rdram_to_dmem(rdram, Z64_DMEM, Z64_INPUT, Z64_LENGTH - 1);
    std::memset(dmem + Z64_DMEM + Z64_EDGE, 0, Z64_CLEAR);
    dma_dmem_to_rdram(rdram, Z64_DMEM, Z64_OUTPUT, Z64_LENGTH - 1);
    if (RSP_MEM_BU(2, 0) == 1) rdram[Z64_OUTPUT - 1] ^= 1;
    return RspExitReason::Broke;
}
