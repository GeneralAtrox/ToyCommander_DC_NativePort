#include "tc_rt.h"

s32 fn_8c0268ca(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 r0;
    u32 r1;

    /* mov r4,r0 ; cmp/eq #-1,r0 ; bf */
    r4 = (u32)param_1;
    if (r4 == 0xffffffffu) {
        /* mov.l 0x8c0a72bc,r2 ; mov.l @r2,r4 */
        r4 = rd32(0x8c0a72bcu);
    }

    /* add #-1,r4 ; shll2 r4 */
    r4 = r4 + 0xffffffffu;
    r4 = r4 << 2;

    /* mov.l @(0x8c0c78a0),r3 ; mov.w #456,r1 ; mov.l @r3,r0 */
    r1 = 456u;
    r0 = rd32(0x8c0c78a0u);

    /* mov.l @(r0,r1),r0 ; mov.l @(r0,r4),r4 */
    r0 = rd32(r0 + r1);
    r4 = rd32(r0 + r4);

    /* mov.w #268,r0 ; mov.l @(r0,r4),r0 ; rts ; add r5,r0 */
    r0 = rd32(r4 + 268u);
    return (s32)(r0 + (u32)param_2);
}
