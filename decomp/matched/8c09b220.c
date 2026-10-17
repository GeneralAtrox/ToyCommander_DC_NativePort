#include "tc_rt.h"

s32 fn_8c09b220(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 r5;
    u32 r3;
    u32 hi;
    u32 lo;

    /* mov.l @(r0,r4),r5 with r0 = 0x1044 */
    r5 = rd32(base + 0x1044u);
    /* mov.b @r5,r3; mov.b @(1,r5),r0 */
    hi = (u32)rd8(r5);
    lo = (u32)rd8(r5 + 1u);
    /* extu.b r3,r3; shll8 r3; mov r3,r5; extu.b r0,r0; add r0,r5 */
    hi &= 0xffu;
    hi = hi << 8;
    r5 = hi;
    lo &= 0xffu;
    r5 = r5 + lo;
    /* mov.l @(r0,r4),r3; add #2,r3; mov.l r3,@(r0,r4) */
    r3 = rd32(base + 0x1044u);
    r3 = r3 + 2u;
    wr32(base + 0x1044u, r3);
    /* rts; mov r5,r0 */
    return (s32)r5;
}
