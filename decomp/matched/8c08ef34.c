#include "tc_rt.h"

void fn_8c08ef34(s32 param_1, s32 param_2)
{
    u32 base;
    u32 addr;
    u8 v;

    if (param_2 > -1) {
        base = rd32((u32)param_1 + 0x38u);
        addr = base + (u32)param_2 * 12u + 9u;
        v = rd8(addr);
        wr8(addr, (u8)(v | 2u));
    }
}
