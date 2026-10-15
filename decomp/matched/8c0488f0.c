#include "tc_rt.h"

u32 fn_8c0488f0(s32 param_1)
{
    u32 r6 = rd32(0x8c0c78a0u);
    u32 r2;
    u32 r4;

    /* mov.l @(r0,r6),r4 with r0 = 0x14c */
    r4 = rd32(r6 + 0x14cu);
    (void)r4;
    /* add #0x4,r0; mov.l @(r0,r6),r2 with r0 = 0x150 */
    r2 = rd32(r6 + 0x150u);
    /* tst r4,r4 only sets T, which nothing below reads. */
    /* mov r5,r4; add #-0x1,r4; shll2 r4 */
    r4 = ((u32)param_1 - 1u) << 2;
    /* mov r2,r0; mov.l @(r0,r4),r0 */
    return rd32(r2 + r4);
}
