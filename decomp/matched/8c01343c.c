#include "tc_rt.h"

/* fabs: clears the sign bit. DN=1, so a denormal operand counts as zero and gives +0. */
static f32 sh_fabs(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    if ((v.u & 0x7f800000u) == 0u) {
        v.u = 0u;
    } else {
        v.u &= 0x7fffffffu;
    }
    return v.f;
}

/* fsqrt: correctly rounded single-precision square root, bit-exact with the SH-4 (DN=1). */
static f32 sh_fsqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    u64 n;
    u64 root;
    u64 rem;
    u64 bit;
    u32 exp;
    u32 mant;
    u32 q;
    s32 e;
    s32 shift;
    s32 eq;

    v.f = x;
    exp = (v.u >> 23) & 0xffu;
    mant = v.u & 0x7fffffu;
    if (exp == 0xffu) {
        if (mant != 0u) {
            v.u |= 0x400000u;
        } else if ((v.u & 0x80000000u) != 0u) {
            v.u = 0x7fbfffffu;
        }
        return v.f;
    }
    if (exp == 0u) {
        /* zero or denormal (DN): signed zero */
        v.u &= 0x80000000u;
        return v.f;
    }
    if ((v.u & 0x80000000u) != 0u) {
        /* sqrt of a negative number: default NaN */
        v.u = 0x7fbfffffu;
        return v.f;
    }

    /* x = n * 2^e with n = 1.mant as a 24-bit integer; make e even */
    n = 0x800000u | mant;
    e = (s32)exp - 150;
    if (e % 2 != 0) {
        n <<= 1;
        e -= 1;
    }
    /* scale n by 4^k so that 2^50 <= n < 2^52; sqrt(n * 2^e) = sqrt(n) * 2^((e - 2k) / 2) */
    shift = 0;
    while (n < ((u64)1 << 50)) {
        n <<= 2;
        shift += 2;
    }
    /* integer square root: root = floor(sqrt(n)), rem = n - root * root */
    root = 0;
    rem = n;
    bit = (u64)1 << 50;
    while (bit > rem) {
        bit >>= 2;
    }
    while (bit != 0) {
        if (rem >= root + bit) {
            rem -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }
    /* root has 26 bits: keep 24, round to nearest even (guard = bit 1, sticky = bit 0 or rem) */
    q = (u32)(root >> 2);
    eq = 2 + (e - shift) / 2;
    if (((root >> 1) & 1u) != 0u && ((root & 1u) != 0u || rem != 0u || (q & 1u) != 0u)) {
        q += 1u;
    }
    if (q == 0x1000000u) {
        q = 0x800000u;
        eq += 1;
    }
    v.u = ((u32)(eq + 150) << 23) | (q & 0x7fffffu);
    return v.f;
}

/* Callee argument block: r4 and r5 set, everything else zero (the callees take only r4 and r5). */
static TcArgs sh_args(u32 r4v, u32 r5v)
{
    TcArgs a = { { 0u, 0u, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u }, { 0u, 0u, 0u, 0u } };

    a.r[0] = r4v;
    a.r[1] = r5v;
    return a;
}

void fn_8c01343c(s32 param_r4)
{
    const u32 sp = 0x8cffdfb0u; /* r15 after the prologue: 0x8cffe000 - 0x50 */
    u32 r4 = (u32)param_r4;
    u32 r2;
    u32 r5;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 off;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    TcArgs a;

    /* prologue: mov.l r13..r10,@-r15 (sts.l PR,@-r15 is not visible to C) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));

    /* 8c01344c .. 8c013452 */
    r2 = rd32(r4 + 0x64u);
    if ((r2 & 0x2000u) == 0u) {
        goto L_8c013714;
    }

    /* 8c013456 .. 8c01346a */
    r5 = rd32(r4 + 0x108u);
    r11 = rd32(r4 + 0x10cu);
    r12 = r5 + 0x54u;
    r13 = rd32(r5 + 0x38u);
    wr32(sp + 0x14u, r5);
    a = sh_args(sp + 0x18u, r5);
    (void)tc_call(0x8c062e1eu, &a);

    /* 8c01346e .. 8c01347a */
    r4 = 0x174u + r11;
    fr3 = rdf32(r4 + 0xcu);
    fr2 = rdf32(r4 + 0x8u);
    if (!(fr2 > fr3)) {
        goto L_8c013488;
    }
    /* 8c01347e */
    fr3 = 1.0f;
    fr3 = -fr3;
    wrf32(sp + 0x8u, fr3);
    goto L_8c0134a2;

L_8c013488:
    if (!(fr3 > fr2)) {
        goto L_8c01349c;
    }
    /* 8c01348c */
    fr3 = 1.0f;
    goto L_8c01349e;

L_8c01349c:
    fr3 = 0.0f;

L_8c01349e:
    wrf32(sp + 0x8u, fr3);

L_8c0134a2:
    /* 8c0134a2 .. 8c0134be */
    fr3 = rdf32(0x8c01351cu);
    a = sh_args(r12 + 0x6cu, sp + 0x24u);
    fr2 = rdf32(r13 + 0x146cu);
    fr2 = fr2 * fr3;
    wrf32(r13 + 0x146cu, fr2);
    fr2 = rdf32(r13 + 0x1470u);
    fr2 = fr2 * fr3;
    wrf32(r13 + 0x1470u, fr2);
    fr0 = tc_callf(0x8c0612ccu, &a);

    /* 8c0134c2 .. 8c0134cc */
    wrf32(sp + 0x10u, fr0);
    a = sh_args(r12 + 0x54u, sp + 0x24u);
    fr0 = tc_callf(0x8c0612e4u, &a);

    /* 8c0134ce .. 8c0134ee */
    fr0 = sh_fsqrt(fr0);
    fr2 = 0.0f;
    fr3 = rdf32(r11 + 0x2d0u);
    fr4 = fr0;
    fr4 = fr4 / fr3;
    fr3 = rdf32(sp + 0x10u);
    fr3 = sh_fabs(fr3);
    fr4 = fr4 * fr3;
    fr3 = rdf32(0x8c013528u);
    fr4 = fr4 * fr3;
    fr3 = 1.0f;
    if (!(fr2 > fr4)) {
        goto L_8c0134f0;
    }
    /* 8c0134ee */
    fr4 = fr2;

L_8c0134f0:
    if (!(fr4 > fr3)) {
        goto L_8c0134f6;
    }
    /* 8c0134f4 */
    fr4 = fr3;

L_8c0134f6:
    /* 8c0134f6 .. 8c01352c */
    fr2 = 0.0f;
    fr3 = rdf32(0x8c01351cu);
    fr4 = fr4 * fr3;
    wrf32(sp + 0xcu, fr4);
    fr1 = rdf32(sp + 0x10u);
    if (!(fr2 > fr1)) {
        goto L_8c01352c;
    }
    /* 8c01350a .. 8c013514 */
    fr3 = rdf32(sp + 0xcu);
    fr1 = rdf32(r13 + 0x146cu);
    fr1 = fr1 + fr3;
    wrf32(r13 + 0x146cu, fr1);
    goto L_8c013548;

L_8c01352c:
    /* 8c01352c .. 8c01353a */
    a = sh_args(r12 + 0x6cu, sp + 0x24u);
    fr0 = tc_callf(0x8c0612ccu, &a);
    fr3 = 0.0f;
    if (!(fr0 > fr3)) {
        goto L_8c013548;
    }
    /* 8c01353c .. 8c013546 */
    fr2 = rdf32(sp + 0xcu);
    fr1 = rdf32(r13 + 0x1470u);
    fr1 = fr1 + fr2;
    wrf32(r13 + 0x1470u, fr1);

L_8c013548:
    /* 8c013548 .. 8c013576 */
    fr4 = rdf32(0x8c013614u);
    fr3 = rdf32(r13 + 0x1474u);
    fr3 = fr3 * fr4;
    wrf32(r13 + 0x1474u, fr3);
    fr3 = rdf32(r13 + 0x1478u);
    fr3 = fr3 * fr4;
    wrf32(r13 + 0x1478u, fr3);
    fr4 = rdf32(0x8c013618u);
    fr3 = rdf32(r13 + 0x1464u);
    fr3 = fr3 * fr4;
    wrf32(r13 + 0x1464u, fr3);
    fr3 = rdf32(r13 + 0x1468u);
    fr3 = fr3 * fr4;
    wrf32(r13 + 0x1468u, fr3);
    a = sh_args(r12 + 0x6cu, sp + 0x18u);
    fr0 = tc_callf(0x8c0612ccu, &a);

    /* 8c01357a .. 8c013588 */
    fr2 = 1.0f;
    fr3 = rdf32(0x8c01361cu);
    fr0 = fr0 * fr3;
    wrf32(sp + 0x4u, fr0);
    if (!(fr0 > fr2)) {
        goto L_8c013590;
    }
    /* 8c01358a */
    wrf32(sp + 0x4u, fr2);

L_8c013590:
    /* 8c013590 .. 8c01359c */
    fr3 = 1.0f;
    fr2 = rdf32(sp + 0x4u);
    fr3 = -fr3;
    if (!(fr3 > fr2)) {
        goto L_8c0135a0;
    }
    /* 8c01359c */
    wrf32(sp + 0x4u, fr3);

L_8c0135a0:
    /* 8c0135a0 .. 8c0135c8 */
    a = sh_args(r12 + 0x54u, sp + 0x24u);
    fr0 = tc_callf(0x8c0612ccu, &a);
    fr3 = fr0;
    fr2 = rdf32(0x8c013620u);
    fr3 = sh_fabs(fr3);
    fr3 = fr3 * fr2;
    fr1 = 1.0f;
    fr4 = fr0;
    wrf32(sp + 0x0u, fr3);
    if (!(fr3 > fr1)) {
        goto L_8c0135c2;
    }
    /* 8c0135be */
    fr3 = 1.0f;
    wrf32(sp + 0x0u, fr3);

L_8c0135c2:
    /* 8c0135c2 .. 8c0135c8 */
    fr3 = 0.0f;
    fr5 = rdf32(0x8c013624u);
    if (!(fr4 > fr3)) {
        goto L_8c01362c;
    }
    /* 8c0135cc .. 8c0135f8 */
    fr1 = 1.0f;
    fr6 = rdf32(sp + 0x4u);
    fr0 = rdf32(sp + 0x0u);
    fr2 = fr6;
    fr2 = sh_fabs(fr2);
    fr2 = -fr2;
    fr2 = fr2 + fr1;
    fr4 = fr6;
    fr0 = fr0 * fr2;
    wrf32(sp + 0x0u, fr0);
    fr3 = rdf32(sp + 0x0u);
    fr2 = rdf32(r13 + 0x1474u);
    fr0 = fr5;
    fr2 = fr0 * fr3 + fr2;
    wrf32(r13 + 0x1474u, fr2);
    fr2 = 0.0f;
    fr3 = rdf32(0x8c013628u);
    fr4 = fr4 * fr3;
    if (!(fr6 > fr2)) {
        goto L_8c013600;
    }
    /* 8c0135fa */
    off = 0x1464u;
    goto L_8c013604;

L_8c013600:
    off = 0x1468u;
    fr4 = -fr4;

L_8c013604:
    /* 8c013604 .. 8c01360a */
    fr1 = rdf32(r13 + off);
    fr1 = fr1 + fr4;
    wrf32(r13 + off, fr1);
    goto L_8c013638;

L_8c01362c:
    /* 8c01362c .. 8c013636 */
    off = 0x1478u;
    fr2 = rdf32(sp + 0x0u);
    fr1 = rdf32(r13 + off);
    fr0 = fr5;
    fr1 = fr0 * fr2 + fr1;
    wrf32(r13 + off, fr1);

L_8c013638:
    /* 8c013638 .. 8c013646 */
    a = sh_args(r12 + 0x54u, sp + 0x30u);
    fr0 = tc_callf(0x8c0612ccu, &a);
    fr3 = 0.0f;
    fr4 = fr0;
    if (!(fr4 > fr3)) {
        goto L_8c013652;
    }
    /* 8c01364c */
    fr2 = rdf32(r11 + 0x2d0u);
    fr4 = fr4 / fr2;

L_8c013652:
    /* 8c013652 .. 8c01366e */
    if (!(fr3 > fr4)) {
        goto L_8c01366e;
    }
    /* 8c013656 .. 8c013666 */
    fr2 = rdf32(r11 + 0x2ccu);
    fr1 = rdf32(sp + 0x8u);
    fr4 = fr4 / fr2;
    fr2 = 1.0f;
    fr2 = -fr2;
    if (!(fr1 == fr2)) {
        goto L_8c01366e;
    }
    /* 8c013668 */
    fr3 = rdf32(0x8c013730u);
    fr4 = fr4 * fr3;

L_8c01366e:
    /* 8c01366e .. 8c01367e */
    fr2 = 0.0f;
    fr3 = rdf32(sp + 0x8u);
    fr3 = fr3 * fr4;
    wrf32(sp + 0x8u, fr3);
    fr5 = rdf32(0x8c013734u);
    if (!(fr2 > fr3)) {
        goto L_8c01368e;
    }
    /* 8c013682 .. 8c0136a4 */
    fr4 = -fr4;
    fr3 = fr4;
    fr3 = sh_fabs(fr3);
    fr3 = fr3 + fr5;
    wrf32(sp + 0x0u, fr3);
    goto L_8c0136a6;

L_8c01368e:
    /* 8c01368e .. 8c013696 */
    fr3 = 0.0f;
    fr2 = rdf32(sp + 0x8u);
    if (!(fr2 > fr3)) {
        goto L_8c0136a6;
    }
    /* 8c013698 .. 8c0136a4 */
    fr0 = rdf32(0x8c013738u);
    fr1 = fr4;
    fr1 = sh_fabs(fr1);
    fr1 = -fr1;
    fr1 = fr1 + fr0;
    wrf32(sp + 0x0u, fr1);

L_8c0136a6:
    /* 8c0136a6 .. 8c0136b6 */
    fr2 = rdf32(sp + 0x0u);
    fr3 = 1.0f;
    if (!(fr2 > fr3)) {
        goto L_8c0136b0;
    }
    /* 8c0136ae */
    wrf32(sp + 0x0u, fr3);

L_8c0136b0:
    /* 8c0136b0 .. 8c0136b8 */
    fr2 = rdf32(sp + 0x0u);
    fr3 = 0.0f;
    if (!(fr3 > fr2)) {
        goto L_8c0136ba;
    }
    /* 8c0136b8 */
    wrf32(sp + 0x0u, fr3);

L_8c0136ba:
    /* 8c0136ba .. 8c0136c0 */
    fr6 = rdf32(0x8c01373cu);
    if (!(fr4 > fr6)) {
        goto L_8c0136de;
    }
    /* 8c0136c2 .. 8c0136dc */
    fr2 = 1.0f;
    fr3 = rdf32(sp + 0x4u);
    fr1 = rdf32(sp + 0x0u);
    fr3 = sh_fabs(fr3);
    fr3 = -fr3;
    fr3 = fr3 + fr2;
    fr0 = fr6;
    fr1 = fr1 * fr3;
    fr3 = rdf32(r13 + 0x1464u);
    fr3 = fr0 * fr1 + fr3;
    wrf32(r13 + 0x1464u, fr3);
    goto L_8c0136fc;

L_8c0136de:
    /* 8c0136de .. 8c0136e0 */
    if (!(fr5 > fr4)) {
        goto L_8c0136fc;
    }
    /* 8c0136e2 .. 8c0136fa */
    fr2 = 1.0f;
    fr3 = rdf32(sp + 0x4u);
    fr1 = rdf32(sp + 0x0u);
    fr3 = sh_fabs(fr3);
    fr3 = -fr3;
    fr3 = fr3 + fr2;
    fr0 = fr6;
    fr1 = fr1 * fr3;
    fr3 = rdf32(r13 + 0x1468u);
    fr3 = fr0 * fr1 + fr3;
    wrf32(r13 + 0x1468u, fr3);

L_8c0136fc:
    /* 8c0136fc .. 8c013706 */
    fr3 = 1.0f;
    fr2 = rdf32(r13 + 0x146cu);
    if (!(fr2 > fr3)) {
        goto L_8c013708;
    }
    wrf32(r13 + 0x146cu, fr3);

L_8c013708:
    /* 8c013708 .. 8c013712 */
    fr3 = 1.0f;
    fr2 = rdf32(r13 + 0x1470u);
    if (!(fr2 > fr3)) {
        goto L_8c013714;
    }
    wrf32(r13 + 0x1470u, fr3);

L_8c013714:
    /* epilogue: the restores of r10..r13 and PR are not observable from C */
    return;
}
