#include "tc_rt.h"

s32 fn_8c05b7d8(u32 param_1)
{
    u8 r0;
    s32 r5;

    r0 = rd8(param_1);
    r5 = 4;
    if (r0 == 0) {
        r5 = 0x50;
    } else if (r0 == 1) {
        r5 = 0x14;
    } else if (r0 == 2) {
        r5 = 0x34;
    } else if (r0 == 3) {
        /* mov.w literal at 0x8c05b858, annotated as 0x000000bc */
        r5 = 0xbc;
    }
    return r5;
}
