#include "tc_rt.h"

s32 fn_8c09dc34(s32 param_1)
{
    u32 r4 = (u32)param_1;
    u32 r9 = sh4_r(9);
    u32 r10 = sh4_r(10);
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    s32 v;
    s32 b;
    u32 result;

    /* 8c09dc34: mov.b @r10,r6 ; mov.b @r10+,r0 ; shar r6 ; extu.b r6,r5 */
    v = (s32)(s8)rd8(r10);
    r6 = (u32)(v >> 1);
    b = v;
    r10 = r10 + 1u;
    r5 = (u32)(u8)r6;

    /* 8c09dc3c: bt/s 8c09dc4c (taken when low bit of r0 is 0) */
    if ((b & 1) != 0) {
        /* 8c09dc40..8c09dc4a */
        r10 = rd32(r4 + 676u) + (((u32)(s32)(s8)rd8(r9)) << 3);
        r9 = r9 + 1u;
    }

    /* 8c09dc4c: compare (u8)[r4+0x5d] with r5 */
    r3 = (u32)rd8(r4 + 93u);

    if (r3 == r5) {
        /* 8c09dc56: loop A */
        r5 = 0;
        r6 = 0;
        r7 = 0;
        for (;;) {
            /* 8c09dc5c */
            v = (s32)(s8)rd8(r10);
            b = (s32)(s8)rd8(r10);
            r10 = r10 + 1u;
            r5 = (u32)(v >> 1);
            r6 = r6 + 1u;
            if ((b & 1) != 0) {
                /* 8c09dc68..8c09dc72 */
                r10 = rd32(r4 + 676u) + (((u32)(s32)(s8)rd8(r9)) << 3);
                r9 = r9 + 1u;
            }
            /* 8c09dc74..8c09dc7e */
            r3 = (u32)rd8(r4 + 93u);
            r2 = (u32)(u8)r5;
            if (r3 != r2) {
                break;
            }
        }

        /* 8c09dc80: bra 8c09dcae */
        for (;;) {
            /* 8c09dcae: tst r6,r6 ; bf/s 8c09dc84 ; add #-1,r6 */
            u32 old = r6;
            r6 = old - 1u;
            if (old == 0) {
                break;
            }
            /* 8c09dc84..8c09dc9c, k = r6 */
            r2 = r4 + 4280u;
            r3 = rd32(r2 + (r6 << 2));
            r5 = (u32)(u8)r5;
            r5 = r3 * r5;
            r7 = r7 + r5;
            v = (s32)(s8)rd8(r10);
            b = (s32)(s8)rd8(r10);
            r10 = r10 + 1u;
            r5 = (u32)(v >> 1);
            /* 8c09dca0: bt 8c09dcae */
            if ((b & 1) != 0) {
                /* 8c09dca2..8c09dcac */
                r10 = rd32(r4 + 676u) + (((u32)(s32)(s8)rd8(r9)) << 3);
                r9 = r9 + 1u;
            }
        }

        /* 8c09dcb4: extu.b r5,r4 ; add r7,r4 */
        r4 = (u32)(u8)r5 + r7;
    } else {
        /* 8c09dcc4: mov r5,r4 */
        r4 = r5;
    }

    /* 8c09dcc6: r5 = r4 >> 1 (arithmetic); if r4 is odd return -1 - r5, else r5 */
    r2 = 1u;
    r5 = (u32)((s32)r4 >> 1);
    if ((r4 & r2) == 0) {
        result = r5;
    } else {
        result = ~r5;
    }

    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    return (s32)result;
}
