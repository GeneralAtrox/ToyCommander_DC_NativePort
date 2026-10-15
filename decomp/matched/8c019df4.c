#include "tc_rt.h"

void fn_8c019df4(s32 param_1)
{
    u32 addr = 0x8c0a4110;

    if (param_1 != 0) {
        wr32(addr, rd32(addr) | 0x20);
    } else {
        wr32(addr, rd32(addr) & 0xffffffdfu);
    }
}
