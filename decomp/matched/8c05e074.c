#include "tc_rt.h"

/* fabs: clear the sign bit. */
static f32 f32_fabs(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;

    v.f = x;
    v.u &= 0x7fffffffu;
    return v.f;
}

/* fsqrt: correctly rounded single-precision square root, in integer arithmetic.
 * Only called with x > 0 (the fcmp/gt before it guards zero, negatives and NaN). */
static f32 f32_sqrt(f32 x)
{
    union {
        f32 f;
        u32 u;
    } v;
    u32 e;
    u32 m;
    s32 ex;
    s32 p;
    s32 be;
    u32 sh;
    u32 mant;
    u32 low;
    u32 half;
    uint64_t k;
    uint64_t root;
    uint64_t rem;
    uint64_t bit;

    v.f = x;
    e = (v.u >> 23) & 0xffu;
    if (e == 0xffu || (v.u & 0x7fffffffu) == 0u) {
        return x;
    }
    m = v.u & 0x7fffffu;
    if (e != 0u) {
        m |= 0x800000u;
        ex = (s32)e - 150;
    } else {
        ex = -149;
        while ((m & 0x800000u) == 0u) {
            m <<= 1;
            ex -= 1;
        }
    }
    if ((ex & 1) != 0) {
        m <<= 1;
        ex -= 1;
    }
    /* value = m * 2^ex with ex even, so sqrt(value) = sqrt(k) * 2^p */
    p = ex / 2 - 13;
    k = (uint64_t)m << 26;

    /* bit-by-bit integer square root: root = floor(sqrt(k)), rem = k - root^2 */
    bit = (uint64_t)1 << 50;
    while (bit > k) {
        bit >>= 2;
    }
    root = 0;
    rem = k;
    while (bit != 0) {
        if (rem >= root + bit) {
            rem -= root + bit;
            root = (root >> 1) + bit;
        } else {
            root >>= 1;
        }
        bit >>= 2;
    }

    /* keep 24 bits of root and round to nearest even; rem != 0 means the root is inexact */
    sh = (root >= ((uint64_t)1 << 25)) ? 2u : 1u;
    mant = (u32)(root >> sh);
    low = (u32)(root & (((uint64_t)1 << sh) - 1u));
    half = 1u << (sh - 1u);
    if (low > half || (low == half && (rem != 0u || (mant & 1u) != 0u))) {
        mant += 1u;
    }
    be = 150 + (s32)sh + p;
    if (mant == (1u << 24)) {
        mant >>= 1;
        be += 1;
    }
    v.u = ((u32)be << 23) | (mant & 0x7fffffu);
    return v.f;
}

/* Argument block for one call. r[0..3] = r4..r7, s[] = the words at @(0..28,r15) (sp = r15 at the call).
 * fr[] is left at zero; the caller sets fr[0] (= fr4) when the callee takes a float. */
static TcArgs tc_args(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0u; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(sp + 4u * i);
    }
    return a;
}

f32 fn_8c05e074(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7)
{
    /* r15 after `sts.l PR,@-r15` and `add #-160,r15`: 0x8cffe000 - 4 - 160 */
    u32 sp = 0x8cffdf5cu;
    u32 sp2 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 sel = 0u;
    u32 s0 = 0u;
    TcArgs a;
    f32 f0 = 0.0f;
    f32 f1 = 0.0f;
    f32 f2 = 0.0f;
    f32 f3 = 0.0f;
    f32 f4 = 0.0f;

    /* prologue: spill the parameters and the global into the frame */
    wr32(sp + 156u, param_r4);
    wr32(sp + 152u, param_r5);
    wr32(sp + 148u, param_r6);
    wr32(sp + 144u, param_r7);
    wrf32(sp + 100u, 0.0f);
    wrf32(sp + 96u, rdf32(0x8c0a0ee4u));

    /* calls 1-3: fn_8c05d5a4 */
    a = tc_args(sp, sp + 132u, rd32(sp + 144u) + 28u, rd32(sp + 144u) + 16u, param_r7);
    (void)tc_call(0x8c05d5a4u, &a);
    a = tc_args(sp, sp + 108u, rd32(sp + 144u) + 16u, rd32(sp + 152u), param_r7);
    (void)tc_call(0x8c05d5a4u, &a);
    a = tc_args(sp, sp + 120u, rd32(sp + 144u) + 28u, rd32(sp + 152u), param_r7);
    (void)tc_call(0x8c05d5a4u, &a);

    /* call 4: fn_8c0612cc(F+132, param_r6) -> A, stored at F+104 */
    a = tc_args(sp, sp + 132u, rd32(sp + 148u), 0u, param_r7);
    f0 = tc_callf(0x8c0612ccu, &a);
    wrf32(sp + 104u, f0);
    f0 = f32_fabs(f0);
    f3 = rdf32(0x8c05e12cu);    /* literal behind `mova`, not annotated in asm.txt */
    if (f0 > f3) {
        goto lab_e0f0;
    }
    goto lab_202;

lab_e0f0:
    /* B = 1.0 / A, stored at F+104 (the bf/s delay slot runs on both paths) */
    f2 = 1.0f;
    f3 = rdf32(sp + 104u);
    f2 = f2 / f3;
    f3 = 0.0f;
    wrf32(sp + 104u, f2);
    if (f2 > f3) {
        wr32(sp + 4u, 0u);
        r3 = 1u;
    } else {
        wr32(sp + 4u, 1u);
        r3 = 0u;
    }
    wr32(sp + 0u, r3);
    sel = rd32(sp + 4u);

    /* call 5: fn_8c0612cc(F+132, F+108 + 12*sel) -> C; D = C * B at F+100 */
    a = tc_args(sp, sp + 132u, sp + 108u + 12u * sel, 0u, param_r7);
    f0 = tc_callf(0x8c0612ccu, &a);
    f3 = rdf32(sp + 104u);
    f0 = f0 * f3;
    wrf32(sp + 100u, f0);

    /* call 6: same target, slot 1 - sel; G = E6 * B at F+96 */
    s0 = rd32(sp + 0u);
    a = tc_args(sp, sp + 132u, sp + 108u + 12u * s0, 0u, param_r7);
    f0 = tc_callf(0x8c0612ccu, &a);
    f2 = 0.0f;
    f3 = rdf32(sp + 104u);
    f0 = f0 * f3;
    wrf32(sp + 96u, f0);
    f1 = rdf32(sp + 100u);
    if (!(f1 > f2)) {
        goto lab_1f0;
    }

    /* D > 0 */
    f4 = f1;
    a = tc_args(sp, rd32(sp + 156u), rd32(sp + 148u), 0u, param_r7);
    a.fr[0] = f4;
    (void)tc_call(0x8c05d54cu, &a);
    a = tc_args(sp, rd32(sp + 156u), rd32(sp + 152u), 0u, param_r7);
    (void)tc_call(0x8c05d586u, &a);

    /* call 9: fn_8c061378(param_r4, [F+144] + 16 + 12*sel) -> E9, pushed at F-4 */
    sel = rd32(sp + 4u);
    a = tc_args(sp, rd32(sp + 156u), rd32(sp + 144u) + 16u + 12u * sel, 0u, param_r7);
    f0 = tc_callf(0x8c061378u, &a);
    sp2 = sp - 4u;
    wrf32(sp2, f0);

    /* call 10: fn_8c05d5d2(fr4 = [[F+144] + 40 + 4*sel]) -> E10 */
    sel = rd32(sp2 + 8u);
    r2 = rd32(sp2 + 148u) + 40u;
    r3 = r2 + 4u * sel;
    f4 = rdf32(r3);
    a = tc_args(sp2, 0u, 0u, 0u, param_r7);
    a.fr[0] = f4;
    f0 = tc_callf(0x8c05d5d2u, &a);
    f3 = rdf32(sp2);            /* fmov.s @r15+,fr3: pop E9 */
    if (!(f0 > f3)) {
        goto lab_202;
    }
    return rdf32(sp + 100u);

lab_1f0:
    /* D <= 0: G > 0 sets D to 0.0, otherwise return the global */
    f3 = rdf32(sp + 96u);
    if (f3 > f2) {
        goto lab_1fc;
    }
    goto lab_320;

lab_1fc:
    wrf32(sp + 100u, 0.0f);

lab_202:
    /* call 11: fn_8c062310(F+60, F+132) */
    a = tc_args(sp, sp + 60u, sp + 132u, 0u, param_r7);
    (void)tc_call(0x8c062310u, &a);
    /* call 12: fn_8c0613cc(F+60); its fr0 is overwritten by call 16 before any read */
    a = tc_args(sp, sp + 60u, sp + 132u, 0u, param_r7);
    (void)tc_callf(0x8c0613ccu, &a);
    /* call 13: fn_8c061bc8(F+48, param_r6) */
    a = tc_args(sp, sp + 48u, rd32(sp + 148u), 0u, param_r7);
    (void)tc_call(0x8c061bc8u, &a);
    /* call 14: fn_8c061bc8(F+36, F+108) */
    a = tc_args(sp, sp + 36u, sp + 108u, 0u, param_r7);
    (void)tc_call(0x8c061bc8u, &a);
    /* call 15: fn_8c05d532(F+36, F+36) */
    a = tc_args(sp, sp + 36u, sp + 36u, 0u, param_r7);
    (void)tc_call(0x8c05d532u, &a);

    /* H = [r7+44] - [r7+40], pushed at F-4 */
    r2 = rd32(sp + 144u);
    f3 = rdf32(r2 + 40u);
    f2 = rdf32(r2 + 44u);
    f2 = f2 - f3;
    sp2 = sp - 4u;
    wrf32(sp2, f2);

    /* call 16: fn_8c05d5c4(F+132) -> E16 */
    a = tc_args(sp2, sp + 132u, 0u, 0u, param_r7);
    f0 = tc_callf(0x8c05d5c4u, &a);
    f3 = rdf32(sp2);            /* fmov.s @r15+,fr3: pop H */
    f3 = f3 * f0;
    wrf32(sp + 32u, f3);

    /* R = Q * I + P, Q = [F+44], P = [r7+40] */
    r3 = rd32(sp + 144u);
    f2 = rdf32(r3 + 40u);
    f0 = rdf32(sp + 44u);
    f2 = f0 * f3 + f2;
    wrf32(sp + 28u, f2);

    /* T1 = S * I at F+56; W = T1*T1 + (V*V + U*U) at F+24 */
    f3 = rdf32(sp + 32u);
    f2 = rdf32(sp + 56u);
    f2 = f2 * f3;
    wrf32(sp + 56u, f2);
    f0 = rdf32(sp + 52u);
    f2 = f0 * f0;
    f0 = rdf32(sp + 48u);
    f1 = f0;
    f2 = f0 * f1 + f2;
    f0 = rdf32(sp + 56u);
    f1 = f0;
    f2 = f0 * f1 + f2;
    wrf32(sp + 24u, f2);

    /* X1 = (R*T1 - Z*V) - Y*U at F+20 */
    f1 = rdf32(sp + 56u);
    f0 = rdf32(sp + 28u);
    f0 = f0 * f1;
    f1 = rdf32(sp + 48u);
    f3 = rdf32(sp + 36u);
    f3 = f3 * f1;
    f0 = f0 - f3;
    f3 = rdf32(sp + 52u);
    f1 = rdf32(sp + 40u);
    f1 = f1 * f3;
    f0 = f0 - f1;
    wrf32(sp + 20u, f0);

    /* BB = (Z*Z + Y*Y) - R*R at F+16 */
    f0 = rdf32(sp + 40u);
    f3 = f0 * f0;
    f0 = rdf32(sp + 36u);
    f2 = rdf32(sp + 28u);
    f1 = f0;
    f3 = f0 * f1 + f3;
    f1 = f3;
    f3 = f2 * f2;
    f1 = f1 - f3;
    wrf32(sp + 16u, f1);

    /* DISC = X1*X1 - W*BB at F+12 (stored before the branch, as in the delay slot) */
    f3 = rdf32(sp + 20u);
    f2 = rdf32(sp + 24u);
    f0 = f3 * f3;
    f2 = f2 * f1;
    f0 = f0 - f2;
    f2 = 0.0f;
    f1 = f0;
    wrf32(sp + 12u, f0);
    if (!(f1 > f2)) {
        goto lab_320;
    }

    /* ROOT1 = (X1 - sqrt(DISC)) / W at F+8 */
    f3 = rdf32(sp + 12u);
    f2 = rdf32(sp + 20u);
    f3 = f32_sqrt(f3);
    f2 = f2 - f3;
    f3 = rdf32(sp + 24u);
    f2 = f2 / f3;
    wrf32(sp + 8u, f2);
    f1 = rdf32(sp + 100u);
    if (!(f2 > f1)) {
        goto lab_320;
    }
    f3 = rdf32(sp + 96u);
    f2 = rdf32(sp + 8u);
    if (f3 > f2) {
        goto lab_32e;
    }

lab_320:
    return rdf32(0x8c0a0ee4u);

lab_32e:
    /* call 17: fn_8c05d54c(param_r4, param_r6, ROOT1) */
    f4 = rdf32(sp + 8u);
    a = tc_args(sp, rd32(sp + 156u), rd32(sp + 148u), 0u, param_r7);
    a.fr[0] = f4;
    (void)tc_call(0x8c05d54cu, &a);
    /* call 18: fn_8c05d586(param_r4, param_r5) */
    a = tc_args(sp, rd32(sp + 156u), rd32(sp + 152u), 0u, param_r7);
    (void)tc_call(0x8c05d586u, &a);
    return rdf32(sp + 8u);
}
