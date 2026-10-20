#include "tc_rt.h"

/* pref @a on a store-queue address: the 32-byte block at a is sent to memory. Words of that block
 * that the function has not stored to yet (not in [r14_entry, a)) hold the block sent 0x40 bytes earlier. */
static void sq_pref_flush(u32 a, u32 r14_entry)
{
    u32 b;
    u32 j;
    u32 w;

    if ((a & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    b = a & 0xffffffe0u;
    for (j = 0u; j < 32u; j = j + 4u) {
        w = b + j;
        if ((w < r14_entry) || (w >= a)) {
            wr32(w, rd32(w - 0x40u));
        }
    }
}

void fn_8c09d080(u32 param_1, s32 param_2)
{
    u32 r0 = 0;
    u32 r1 = 0;
    u32 r2 = 0;
    u32 r3 = 0;
    u32 r4 = 0;
    u32 r5 = 0;
    u32 r6 = 0;
    u32 r7 = 0;
    u32 r8 = 0;
    u32 r9 = 0;
    u32 r10 = 0;
    u32 r11 = 0;
    u32 r13 = 0;
    u32 r14 = 0;
    u32 r14_entry = 0;
    u32 t = 0;
    u32 x = 0;
    u32 w = 0;
    u32 i = 0;
    TcArgs args;

    r4 = param_1;
    r6 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r14_entry = r14;

    r7 = rd32(r4 + 4u);
    r5 = (u32)rd8(r7 + 2u);
    w = (u32)(s32)(s16)rd16(r7);
    r3 = rd32(r4 + 8u);
    t = w & 1u;
    r0 = 0u;
    if (t != 0u) {
        r2 = rd32(r7 + 4u);
        r13 = r14 + r2;
    }

L096:
    r1 = r0 & 0xffu;
    w = (u32)(s32)(s16)rd16(r7 + 8u);
    r7 = r7 + 8u;
    r5 = r5 + r1;
    t = w & 1u;
    r0 = (u32)((s32)w >> 1);
    r2 = rd32(r3 + r0);
    if (t != 0u) {
        goto L0aa;
    }
    t = (u32)(r2 == r6);
    r0 = (u32)(s32)(s8)rd8(r7 + 2u);
    if (t != 0u) {
        goto L096;
    }

L0aa:
    wr32(r4 + 4u, r7);
    wr32(r4 + 0x10u, r2);
    r0 = r8;

L0b2:
    x = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    r8 = x;
    sq_pref_flush(r14, r14_entry);
    t = x & 1u;
    r8 = (u32)((s32)x >> 1);
    r6 = rd32(r13);
    r13 = r13 + 4u;
    r8 = r8 << 2;
    if (t != 0u) {
        goto L05c;
    }

L0be:
    r1 = rd32(r0 + r8);
    r6 = r6 + r11;
    x = (u32)(s32)(s8)rd8(r10);
    r10 = r10 + 1u;
    r8 = x;
    r6 = r6 + r1;
    r11 = r11 + r1;
    wr32(r14, r6);
    t = x & 1u;
    r8 = (u32)((s32)x >> 1);
    r8 = r8 << 2;
    if (t != 0u) {
        goto L06c;
    }

    r2 = rd32(r13);
    r13 = r13 + 4u;
    r5 = r5 - 1u;
    t = (u32)(r5 == 0u);
    r3 = rd32(r0 + r8);

L0d6:
    r11 = r11 + r3;
    r2 = r2 + r11;
    wr32(r14 + 4u, r2);
    r14 = r14 + 8u;
    if (t == 0u) {
        goto L0b2;
    }

    /* 0x8c09d0e0: loop finished, tail jump through S[4] */
    sh4_set_r(12, 0u);
    r6 = rd32(r4 + 0x10u);
    r8 = r0;

    sh4_set_r(8, r8);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        args.rlo[i] = 0u;
    }
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    (void)tc_call(r6, &args);
    return;

L05c:
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = r10 << 2;
    r10 = r10 << 1;
    r10 = r10 + r3;
    goto L0be;

L06c:
    r10 = (u32)(s32)(s8)rd8(r9);
    r9 = r9 + 1u;
    r7 = rd32(r4);
    r10 = r10 << 2;
    r2 = rd32(r13);
    r13 = r13 + 4u;
    r10 = r10 << 1;
    r3 = rd32(r0 + r8);
    r5 = r5 - 1u;
    t = (u32)(r5 == 0u);
    r10 = r10 + r7;
    goto L0d6;
}
