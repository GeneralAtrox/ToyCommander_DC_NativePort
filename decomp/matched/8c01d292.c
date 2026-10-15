#include "tc_rt.h"

u32 fn_8c01d292(u32 param_2, u32 param_3)
{
    TcArgs a = {{0, 0, 0, 0}, {0}, {0}, {0}};
    u32 r0;
    u32 ca;
    f32 fr0;
    s16 low;

    /* mov.l r5,@r15 : local at r15 = 0x8cffe000 - 12 */
    wr32(0x8cffdff4u, param_3);

    /* jsr @r3 -> 0x8c01be88 (r4 = param_2) */
    a.r[0] = param_2;
    r0 = tc_call(0x8c01be88u, &a);

    /* exts.w r0,r4 ; cmp/eq r2,r4 with r2 = 196 */
    low = (s16)(u16)r0;
    if ((s32)low == 196) {
        /* bsr 0x8c01ca2c (r4 = param_2) */
        a.r[0] = param_2;
        ca = tc_call(0x8c01ca2cu, &a);

        /* mov.l @r15,r6 ; mov r0,r5 ; bsr 0x8c01cae6 */
        a.r[0] = param_2;
        a.r[1] = ca;
        a.r[2] = param_3;
        r0 = tc_call(0x8c01cae6u, &a);

        /* extu.b r0,r0 ; cmp/eq #1,r0 ; bra -> return 1 or 0 */
        return ((u8)r0 == 1u) ? 1u : 0u;
    }

    /* LAB_8c01d2c0: jsr @r1 -> 0x8c01c0e8 (r4 = param_2) */
    a.r[0] = param_2;
    fr0 = tc_callf(0x8c01c0e8u, &a);

    /* mov.l @r15,r5 ; fmov fr0,fr4 ; bsr 0x8c01cc22 (r4 = param_2) */
    a.r[0] = param_2;
    a.r[1] = param_3;
    a.fr[0] = fr0;
    r0 = tc_call(0x8c01cc22u, &a);

    /* extu.b r0,r0 ; cmp/eq #1,r0 */
    return ((u8)r0 == 1u) ? 1u : 0u;
}
