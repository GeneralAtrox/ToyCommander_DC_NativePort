#include "tc_rt.h"

/* Calls a callee that takes integer arguments in r4..r6. The fr4..fr11 arguments are left at zero. */
static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs a = { { r4, r5, r6, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(target, &a);
}

/* Calls a callee with one integer argument in r4 and reads its float result from fr0. */
static f32 call_f(u32 target, u32 r4)
{
    TcArgs a = { { r4, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_callf(target, &a);
}

/* One bit of the radicand R = m << F, where m is 24 bits and F is 27 or 28. */
static u32 radicand_bit(u32 m, u32 F, u32 j)
{
    if (j < F || j - F >= 24u) {
        return 0u;
    }
    return (m >> (j - F)) & 1u;
}

/* fsqrt, correctly rounded to f32 (round to nearest, ties to even) as on the SH-4 FPU.
 * Digit-by-digit integer square root; no double is used. */
static f32 sqrt_f32(f32 x)
{
    union { f32 f; u32 u; } v;
    u32 bits, E, M, m, F, root, rem, trial, mant, i, p;
    s32 e, q;

    v.f = x;
    bits = v.u;
    E = (bits >> 23) & 0xffu;
    M = bits & 0x7fffffu;
    if (E == 0xffu) {
        if (M != 0u) {
            v.u = bits | 0x400000u;      /* NaN, quieted */
            return v.f;
        }
        if ((bits & 0x80000000u) != 0u) {
            v.u = 0x7fbfffffu;           /* -inf: SH-4 default NaN */
            return v.f;
        }
        return x;                        /* +inf */
    }
    if (E == 0u && M == 0u) {
        return x;                        /* +-0 keeps its sign */
    }
    if ((bits & 0x80000000u) != 0u) {
        v.u = 0x7fbfffffu;               /* negative: SH-4 default NaN */
        return v.f;
    }

    /* x = m * 2^e with 2^23 <= m < 2^24 */
    if (E == 0u) {
        m = M;
        e = -149;
        while (m < 0x800000u) {
            m <<= 1;
            e -= 1;
        }
    } else {
        m = M | 0x800000u;
        e = (s32)E - 150;
    }

    /* sqrt(x) = sqrt(R) * 2^((e - F) / 2) with R = m << F and e - F even */
    F = (e % 2 != 0) ? 27u : 28u;
    root = 0u;
    rem = 0u;
    for (i = 0u; i < 26u; i++) {
        p = 25u - i;
        rem = (rem << 2) | (radicand_bit(m, F, 2u * p + 1u) << 1) | radicand_bit(m, F, 2u * p);
        trial = (root << 2) | 1u;
        root <<= 1;
        if (rem >= trial) {
            rem -= trial;
            root |= 1u;
        }
    }

    /* root is in [2^25, 2^26): keep 24 bits and round with the guard bit and the sticky bits */
    mant = root >> 2;
    q = (e - (s32)F) / 2 + 2;            /* sqrt(x) = mant * 2^q before rounding */
    if (((root >> 1) & 1u) != 0u && ((root & 1u) != 0u || rem != 0u || (mant & 1u) != 0u)) {
        mant += 1u;
        if (mant == 0x1000000u) {
            mant = 0x800000u;
            q += 1;
        }
    }
    v.u = ((u32)(q + 150) << 23) | (mant & 0x7fffffu);
    return v.f;
}

void fn_8c0633cc(s32 param_2, s32 param_3)
{
    u32 p = (u32)param_2;      /* r13 */
    u32 q = (u32)param_3;      /* r12 */
    u32 g = 0x8c0a76cc;        /* r11: global constant address */
    u32 sp = 0x8cffdfb4;       /* r15 after the frame is reserved */
    u32 target;
    s32 ival;
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10;
    f32 s_m4, s_0, s_30, s_34, s_38;   /* frame slots at sp-4, sp, sp+0x30, sp+0x34, sp+0x38 */

    target = rd32(p + 0x8c);
    if (target != 0) {
        call_r(target, q, p, 0);
    }

    fr5 = rdf32(p + 0x48);
    fr6 = rdf32(p + 0x4c);
    fr7 = rdf32(g);
    fr4 = rdf32(p + 0x50);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    s_38 = fr4;
    s_34 = fr6;
    s_30 = fr5;

    fr0 = rdf32(g);
    fr8 = rdf32(p + 0x54);
    fr5 = rdf32(q + 0x24);
    fr9 = rdf32(p + 0x58);
    fr6 = rdf32(q + 0x28);
    fr5 = fr0 * fr8 + fr5;
    fr4 = rdf32(p + 0x5c);
    fr7 = rdf32(q + 0x2c);
    fr6 = fr0 * fr9 + fr6;
    fr7 = fr0 * fr4 + fr7;
    fr3 = 1.0f;
    wrf32(q + 0x2c, fr7);
    wrf32(q + 0x28, fr6);
    wrf32(q + 0x24, fr5);

    fr2 = rdf32(g);
    fr1 = rdf32(0x8c063548);
    fr2 = fr2 + fr3;
    fr8 = s_30;
    fr7 = rdf32(q + 0x24);
    fr9 = s_34;
    fr6 = rdf32(q + 0x28);
    fr10 = fr2;
    fr10 = fr10 * fr1;
    fr4 = s_38;
    fr5 = rdf32(q + 0x2c);
    fr0 = fr10;
    fr7 = fr0 * fr8 + fr7;
    fr5 = fr0 * fr4 + fr5;
    fr6 = fr0 * fr9 + fr6;
    wrf32(q + 0x2c, fr5);
    wrf32(q + 0x28, fr6);
    wrf32(q + 0x24, fr7);

    fr9 = s_30;
    fr5 = rdf32(p + 0x54);
    fr8 = s_34;
    fr7 = rdf32(p + 0x58);
    fr5 = fr5 + fr9;
    fr4 = s_38;
    fr6 = rdf32(p + 0x5c);
    fr7 = fr7 + fr8;
    fr6 = fr6 + fr4;
    wrf32(p + 0x5c, fr6);
    wrf32(p + 0x58, fr7);
    wrf32(p + 0x54, fr5);

    fr9 = rdf32(p + 0x60);
    fr7 = rdf32(p + 0x78);
    fr8 = rdf32(p + 0x64);
    fr6 = rdf32(p + 0x7c);
    fr10 = rdf32(g);
    fr4 = rdf32(p + 0x68);
    fr5 = rdf32(p + 0x80);
    fr0 = fr10;
    fr6 = fr0 * fr8 + fr6;
    fr5 = fr0 * fr4 + fr5;
    fr7 = fr0 * fr9 + fr7;
    wrf32(p + 0x80, fr5);
    wrf32(p + 0x7c, fr6);
    wrf32(p + 0x78, fr7);

    call_r(0x8c062d38, p + 0x6c, p + 0x24, p + 0x78);

    fr3 = rdf32(g);
    fr2 = fr3;
    fr2 = fr2 * fr3;
    s_m4 = fr2;
    fr0 = call_f(0x8c0612e4, p + 0x6c);

    fr3 = s_m4;
    fr3 = fr3 * fr0;
    s_0 = fr3;
    fr2 = rdf32(0x8c063554);
    if (fr3 > fr2) {
        call_r(0x8c063a0c, sp + 0x20, q, 0);
        call_r(0x8c0612f4, sp + 4, p + 0x6c, 0);

        fr3 = s_0;
        fr2 = rdf32(0x8c063560);
        fr3 = sqrt_f32(fr3);
        fr3 = fr3 * fr2;
        ival = sh4_ftrc(fr3);
        call_r(0x8c06379e, sp + 0x10, sp + 4, 0u - (u32)ival);

        call_r(0x8c0637d2, sp + 0x20, sp + 0x20, sp + 0x10);
        call_r(0x8c063e9e, q, sp + 0x20, 0);
    }

    target = rd32(p + 0x90);
    if (target != 0) {
        call_r(target, q, p, 0);
    }
}
