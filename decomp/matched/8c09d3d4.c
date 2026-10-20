#include "tc_rt.h"

/* pref @a on a store-queue address: the slot's bytes not stored since the last send still hold the block
 * sent 0x40 bytes earlier, so the pref sends that copy: words a..end of its 32-byte slot come from a-0x40. */
static void sq_pref(u32 a)
{
    u32 x;
    u32 end;
    if ((a & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    end = (a & 0xffffffe0u) + 0x20u;
    for (x = a; x < end; x += 4u) {
        wr32(x, rd32(x - 0x40u));
    }
}

void fn_8c09d3d4(u32 param_1, s32 param_2)
{
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 r8 = 0;
    u32 r9 = 0;
    u32 r10 = 0;
    u32 r11 = 0;
    u32 r13 = 0;
    u32 r14 = 0;
    u32 t = 0;
    u32 i = 0;
    TcArgs a;

    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r6 = (u32)param_2;

    /* 8c09d3d4 */
    r7 = rd32(param_1 + 4u);
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    r5 = r0 & 0xffu;
    r0 = (u32)(s32)(s16)rd16(r7);
    r3 = rd32(param_1 + 8u);
    t = r0 & 1u;
    r0 = (u32)((s32)r0 >> 1);
    r0 = 0u;
    if (t == 0u) goto L3ea;
    r2 = rd32(r7 + 4u);
    r13 = r14 + r2;

L3ea:
    r1 = r0 & 0xffu;
    r0 = (u32)(s32)(s16)rd16(r7 + 8u);
    r7 = r7 + 8u;
    r5 = r5 + r1;
    t = r0 & 1u;
    r0 = (u32)((s32)r0 >> 1);
    r2 = rd32(r3 + r0);
    if (t != 0u) goto L3fe;
    t = (r2 == r6) ? 1u : 0u;
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    if (t != 0u) goto L3ea;

L3fe:
    wr32(param_1 + 4u, r7);
    wr32(param_1 + 0x10u, r2);
    r0 = r8;

    /* loop C: 8c09d404 */
L404:
    r8 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    sq_pref(r14);
    r2 = rd32(r13);
    r13 = r13 + 4u;
    t = r8 & 1u;
    r8 = (u32)((s32)r8 >> 1);
    r8 = r8 << 2;
    if (t != 0u) goto L3a0;
    r3 = rd32(r0 + r8);
    r11 = r11 + r3;

L414:
    r8 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    r2 = r2 + r11;
    t = r8 & 1u;
    r8 = (u32)((s32)r8 >> 1);
    r8 = r8 << 2;
    if (t != 0u) goto L3b0;
    r7 = rd32(r0 + r8);
    r11 = r11 + r7;

L422:
    r8 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    r7 = r7 << 16;
    r7 = r7 + r2;
    wr32(r14, r7);
    t = r8 & 1u;
    r8 = (u32)((s32)r8 >> 1);
    r8 = r8 << 2;
    if (t != 0u) goto L3c0;
    r3 = rd32(r0 + r8);
    r7 = rd32(r13);
    r13 = r13 + 4u;
    r11 = r11 + r3;

L436:
    r2 = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    r7 = r7 + r11;
    t = r2 & 1u;
    r2 = (u32)((s32)r2 >> 1);
    r2 = r2 << 2;
    if (t == 0u) goto L44a;
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r10 = r10 << 2;
    r3 = rd32(param_1);
    r10 = r10 << 1;
    r10 = r10 + r3;

L44a:
    r6 = rd32(r0 + r2);
    r5 = r5 - 1u;
    t = (r5 == 0u) ? 1u : 0u;
    r11 = r11 + r6;
    r6 = r6 << 16;
    r6 = r6 + r7;
    wr32(r14 + 4u, r6);
    r14 = r14 + 8u;
    if (t == 0u) goto L404;

    /* 8c09d45a: exit, tail jump through [r4+0x10] */
    r8 = r0;
    r6 = rd32(param_1 + 0x10u);
    sh4_set_r(8, r8);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, 0u);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    a.r[0] = param_1;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    a.rlo[0] = 0u;
    a.rlo[1] = 0u;
    a.rlo[2] = 0u;
    a.rlo[3] = 0u;
    (void)tc_call(r6, &a);
    return;

    /* loop-body side blocks (entered by bt/s and bf/s above) */
L3a0:
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r1 = rd32(r0 + r8);
    r10 = r10 << 2;
    r3 = rd32(param_1);
    r11 = r11 + r1;
    r10 = r10 << 1;
    r10 = r10 + r3;
    goto L414;

L3b0:
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r10 = r10 << 2;
    r7 = rd32(r0 + r8);
    r3 = rd32(param_1);
    r11 = r11 + r7;
    r10 = r10 << 1;
    r10 = r10 + r3;
    goto L422;

L3c0:
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r3 = rd32(r0 + r8);
    r10 = r10 << 2;
    r1 = rd32(param_1);
    r10 = r10 << 1;
    r7 = rd32(r13);
    r13 = r13 + 4u;
    r11 = r11 + r3;
    r10 = r10 + r1;
    goto L436;
}
