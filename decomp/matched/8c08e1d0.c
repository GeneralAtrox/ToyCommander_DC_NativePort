#include "tc_rt.h"

void fn_8c08e1d0(u32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6, s32 param_7)
{
    s32 r14;
    s32 r1;

    /* delay slot of the first bt/s: r14 = param_6 (@(4,r15) at entry) */
    r14 = param_6;
    if (param_1 == 0) {
        return;
    }
    if (rd32(param_1 + 0x18) == 0) {
        return;
    }
    if (r14 <= 0) {
        r14 = (s32)rd32(param_1 + 0x18);
    }
    if (param_2 != 0) {
        wr32(param_1, (u32)param_2);
    }
    /* tst r6,r6; bf -> block; else compare @(0x18) with r14 and skip block on equal */
    if (!(param_3 == 0 && (s32)rd32(param_1 + 0x18) == r14)) {
        if (r14 == 2) {
            r1 = param_3;
        } else {
            r1 = (s32)rd32(param_1);
        }
        wr32(param_1 + 0x4, (u32)r1);
    }
    /* delay slot of bf/s always stores 0 to @(0xc) */
    wr32(param_1 + 0xc, 0);
    if (param_4 > 0) {
        wr32(param_1 + 0x8, (u32)param_4);
    }
    if (param_5 > 0) {
        wr32(param_1 + 0x10, (u32)param_5);
    }
    if (r14 > 0) {
        wr32(param_1 + 0x18, (u32)r14);
    }
    if (param_7 > 0) {
        wr32(param_1 + 0x1c, (u32)param_7);
    }
}
