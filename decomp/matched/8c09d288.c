#include "tc_rt.h"

/* sign-extending loads and arithmetic shift right by one (shar) */
static u32 ld8s(u32 a)
{
    return (u32)(s32)(s8)rd8(a);
}

static u32 ld16s(u32 a)
{
    return (u32)(s32)(s16)rd16(a);
}

static u32 shar1(u32 v)
{
    return (u32)(((s32)v) >> 1);
}

/* pref @a: sends the 32-byte store-queue block containing a. Words of that block not yet
 * stored by this call (word index >= (a & 0x1f) >> 2) still hold the block sent 0x40 bytes earlier. */
static void sq_pref(u32 a)
{
    u32 b = a & 0xffffffe0u;
    u32 k = (a - b) >> 2;

    if ((a & 0xfc000000u) != 0xe0000000u) {
        return; /* not the store-queue window: pref has no effect */
    }
    for (; k < 8u; k = k + 1u) {
        wr32(b + 4u * k, rd32(b - 0x40u + 4u * k));
    }
}

void fn_8c09d288(u32 param_1, s32 param_2)
{
    u32 r4, r5, r6, r7, r8, r9, r10, r11, r12, r13, r14;
    u32 r0, r1, r2, r3, t, target, i;
    TcArgs args;

    r4 = param_1;
    r6 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);

    /* 8c09d288 */
    r7 = rd32(r4 + 4u);
    r5 = rd8(r7 + 2u);
    r0 = ld16s(r7);
    r3 = rd32(r4 + 8u);
    t = r0 & 1u;
    r0 = shar1(r0);
    r0 = 0u; /* delay slot: mov #0,r0 */
    if (t == 0u) goto L29e;
    r2 = rd32(r7 + 4u);
    r13 = r14 + r2;

L29e:
    r1 = r0 & 0xffu;
    r0 = ld16s(r7 + 8u);
    r7 = r7 + 8u;
    r5 = r5 + r1;
    t = r0 & 1u;
    r0 = shar1(r0);
    r2 = rd32(r3 + r0); /* delay slot: mov.l @(r0,r3),r2 */
    if (t != 0u) goto L2b2;
    t = (r2 == r6) ? 1u : 0u;
    r0 = ld8s(r7 + 2u); /* delay slot */
    if (t != 0u) goto L29e;

L2b2:
    wr32(r4 + 4u, r7);
    wr32(r4 + 0x10u, r2);
    r0 = r8;

L2ba:
    r8 = ld8s(r10);
    r10 = r10 + 1u;
    sq_pref(r14); /* pref @r14 (no delay-slot effects; it only sends the store-queue block) */
    t = r8 & 1u;
    r8 = shar1(r8);
    r8 = r8 - 0x80u; /* delay slot */
    if (t == 0u) goto L2d2;
    r3 = ld8s(r9);
    r9 = r9 + 1u;
    r10 = rd32(r4);
    r3 = r3 << 3;
    r10 = r10 + r3;

L2d2:
    r8 = r8 << 2;
    r1 = ld8s(r10);
    r10 = r10 + 1u;
    r3 = rd32(r0 + r8);
    t = r1 & 1u;
    r1 = shar1(r1);
    r12 = r12 + r3;
    r1 = r1 - 0x80u; /* delay slot */
    if (t == 0u) goto L2ea;
    r10 = ld8s(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = (r10 << 3) + r3;

L2ea:
    r8 = ld8s(r10);
    r10 = r10 + 1u;
    r1 = r1 << 2;
    r3 = rd32(r0 + r1);
    t = r8 & 1u;
    r8 = shar1(r8);
    r8 = r8 << 2;
    r3 = r3 << 16;
    r12 = r12 + r3; /* delay slot */
    if (t == 0u) goto L304;
    r10 = ld8s(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = (r10 << 3) + r3;

L304:
    r2 = rd32(r13);
    r13 = r13 + 4u;
    r3 = rd32(r0 + r8);
    r11 = r11 + r3;
    r8 = ld8s(r10);
    r10 = r10 + 1u;
    r2 = r2 + r11;
    t = r8 & 1u;
    r8 = shar1(r8);
    r8 = r8 << 2; /* delay slot */
    if (t == 0u) goto L31e;
    r10 = ld8s(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = (r10 << 3) + r3;

L31e:
    r3 = rd32(r0 + r8);
    r11 = r11 + r3;
    r8 = ld8s(r10);
    r10 = r10 + 1u;
    r3 = r3 << 16;
    r3 = r3 + r12;
    r3 = r3 + r2;
    wr32(r14, r3);
    t = r8 & 1u;
    r8 = shar1(r8);
    r8 = r8 - 0x80u; /* delay slot */
    if (t == 0u) goto L33c;
    r10 = ld8s(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = (r10 << 3) + r3;

L33c:
    r8 = r8 << 2;
    r3 = rd32(r0 + r8);
    r8 = ld8s(r10);
    r10 = r10 + 1u;
    r12 = r12 + r3;
    t = r8 & 1u;
    r8 = shar1(r8);
    r8 = r8 - 0x80u; /* delay slot */
    if (t == 0u) goto L354;
    r10 = ld8s(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = (r10 << 3) + r3;

L354:
    r8 = r8 << 2;
    r3 = rd32(r0 + r8);
    r8 = ld8s(r10);
    r10 = r10 + 1u;
    r3 = r3 << 16;
    r12 = r12 + r3;
    t = r8 & 1u;
    r8 = shar1(r8);
    r8 = r8 << 2; /* delay slot */
    if (t == 0u) goto L36e;
    r10 = ld8s(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = (r10 << 3) + r3;

L36e:
    r7 = rd32(r13);
    r13 = r13 + 4u;
    r3 = rd32(r0 + r8);
    r8 = ld8s(r10);
    r10 = r10 + 1u;
    r11 = r11 + r3;
    t = r8 & 1u;
    r8 = shar1(r8);
    r7 = r7 + r11; /* delay slot */
    if (t == 0u) goto L386;
    r10 = ld8s(r9);
    r9 = r9 + 1u;
    r3 = rd32(r4);
    r10 = (r10 << 3) + r3;

L386:
    r8 = r8 << 2;
    r3 = rd32(r0 + r8);
    r5 = r5 - 1u;
    t = (r5 == 0u) ? 1u : 0u;
    r11 = r11 + r3;
    r3 = r3 << 16;
    r3 = r3 + r12;
    r3 = r3 + r7;
    wr32(r14 + 4u, r3);
    r14 = r14 + 8u; /* delay slot */
    if (t == 0u) goto L2ba;

    /* 8c09d39a: jmp @r6 with delay slot mov r0,r8 */
    r6 = rd32(r4 + 0x10u);
    r8 = r0;

    sh4_set_r(8, r8);
    sh4_set_r(9, r9);
    sh4_set_r(10, r10);
    sh4_set_r(11, r11);
    sh4_set_r(12, r12);
    sh4_set_r(13, r13);
    sh4_set_r(14, r14);

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (i = 0u; i < 8u; i = i + 1u) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(0x8cffe000u + 4u * i);
    }
    for (i = 0u; i < 4u; i = i + 1u) {
        args.rlo[i] = 0u;
    }
    target = r6;
    (void)tc_call(target, &args);
}
