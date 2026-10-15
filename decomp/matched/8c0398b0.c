#include "tc_rt.h"

u32 fn_8c0398b0(s32 param_1, s32 param_2, u32 param_r5)
{
    u32 addr;

    /* tst r5,r5 only sets T, and nothing branches on it: r5 is not read. */
    (void)param_r5;
    /* mov r6,r0; add #-1,r0; shll2 r0; mov.l @(r0,r4),r0 (in the rts delay slot) */
    addr = (u32)param_1 + (((u32)param_2 - 1u) << 2);
    return rd32(addr);
}
