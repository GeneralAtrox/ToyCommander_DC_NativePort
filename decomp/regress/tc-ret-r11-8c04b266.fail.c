#include "tc_rt.h"

/* FAIL fixture: Ghidra's prototype says the result is in r11 (callee-saved; the best index so far), TcSig resolves
 * it to r0. This version returns the r11 value on the early exit, where r0 is the loop index. */

s32 fn_8c04b266(void)
{
    u32 base = 0x8c0da3b4u;
    u32 stride = 128u + 0x1cu;
    u32 sp = 0x8cffe000u - 0x14u;
    s32 count = 128;
    s32 i;
    s32 best = -1;
    u32 min = 0xffffffffu;

    for (i = 0; i < count; i++) {
        u32 p = base + (u32)i * stride;
        u32 v;

        if (rd16(p + 8u) == 0) {
            return best;
        }
        if (rd16(p + 10u) != 0) {
            continue;
        }
        wr32(sp, p);
        v = rd32(p);
        if (v == 0u) {
            continue;
        }
        if (v >= min) {
            continue;
        }
        best = i;
        min = v;
    }

    if (best >= 0) {
        TcArgs a = {0};
        a.r[0] = base + (u32)best * stride;
        tc_call(0x8c04b17au, &a);
    }
    return best;
}
