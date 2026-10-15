#include "tc_rt.h"

void fn_8c020c86(u32 param_1, u32 param_2, u32 param_3, s32 param_4)
{
    u32 r4;
    u32 table;
    u32 obj;
    u32 ptr;
    u32 base;

    if (param_4 == 0) {
        return;
    }
    r4 = (u32)param_4;
    if (param_4 == -1) {
        r4 = rd32(0x8c0a72bcu);
    }
    /* table = *(*(0x8c0c78a0) + 456), obj = table[r4 - 1] */
    r4 = (r4 - 1u) << 2;
    table = rd32(rd32(0x8c0c78a0u) + 456u);
    obj = rd32(table + r4);
    ptr = rd32(obj + 256u);
    if ((s32)rd32(ptr) < 7) {
        return;
    }
    base = rd32(obj + 268u);
    /* fr4, fr5, fr6 stored as raw 32-bit values */
    wr32(base + 216u, param_1);
    wr32(base + 220u, param_2);
    wr32(base + 224u, param_3);
}
