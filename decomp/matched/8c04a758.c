#include "tc_rt.h"

void fn_8c04a758(s32 param_1, s32 param_2)
{
    s32 clamped;
    u8 level;
    u32 p;

    if (param_2 < 0) {
        clamped = 0;
    } else if (param_2 > 0x7f) {
        clamped = 0x7f;
    } else {
        clamped = param_2;
    }
    level = (u8)(clamped >> 2);
    p = 0x8c0d99a8u + (u32)param_1 * 0x24u;
    wr8(p + 0x20u, level);
    if (rd32(0x8c0da2acu) == 0) {
        wr8(p + 0x1fu, level);
    } else {
        wr8(p + 0x1fu, 0x0fu);
    }
}
