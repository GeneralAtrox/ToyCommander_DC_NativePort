#include "tc_rt.h"

void fn_8c04a7a0(s32 param_1, s32 param_2)
{
    s32 v = param_2;
    u32 offs;

    if (v < 0) {
        v = 0;
    } else if (v > 0x7f) {
        v = 0x7f;
    }
    v = v >> 3;
    offs = ((u32)param_1 * 9u) << 2;
    wr8(0x8c0d99c6u + offs, (u8)v);
}
