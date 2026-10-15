#include "tc_rt.h"

/* SH-4 fsqrt: correctly rounded single-precision square root, done with integer
 * arithmetic on the bit pattern so that no double is used. */
static f32 fsqrt_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } cv;
    unsigned long long n, root, rem, bit;
    u32 e, sig, q, rbits, half, shift;
    s32 ex, e2;

    cv.f = x;
    if ((cv.u & 0x7fffffffu) == 0u) {
        return x;                                       /* +-0 */
    }
    if ((cv.u & 0x7f800000u) == 0x7f800000u) {
        if ((cv.u & 0x007fffffu) != 0u || (cv.u & 0x80000000u) == 0u) {
            return x;                                   /* NaN or +inf */
        }
        cv.u = 0x7fbfffffu;                             /* -inf: default NaN */
        return cv.f;
    }
    if ((cv.u & 0x80000000u) != 0u) {
        cv.u = 0x7fbfffffu;                             /* negative: default NaN */
        return cv.f;
    }

    /* Positive, finite, non-zero: value = sig * 2^ex with sig in [2^23, 2^24). */
    e = (cv.u >> 23) & 0xffu;
    sig = cv.u & 0x007fffffu;
    if (e == 0u) {
        ex = -149;
        while ((sig & 0x00800000u) == 0u) {
            sig <<= 1;
            ex--;
        }
    } else {
        sig |= 0x00800000u;
        ex = (s32)e - 150;
    }
    if ((ex & 1) != 0) {                                /* make the exponent even */
        sig <<= 1;
        ex--;
    }

    /* root = floor(sqrt(sig * 2^38)), rem = remainder (non-zero means inexact). */
    n = (unsigned long long)sig << 38;
    root = 0;
    rem = n;
    bit = 1ull << 62;
    while (bit > n) {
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

    /* Round the 31- or 32-bit root to 24 bits, nearest-even. */
    shift = (root >= 0x80000000ull) ? 8u : 7u;
    q = (u32)(root >> shift);
    rbits = (u32)(root & ((1ull << shift) - 1ull));
    half = 1u << (shift - 1u);
    if (rbits > half || (rbits == half && (rem != 0ull || (q & 1u) != 0u))) {
        q++;
    }
    if (q == 0x01000000u) {
        q >>= 1;
        shift++;
    }

    e2 = (s32)shift + ex / 2 - 19;
    cv.u = ((u32)(e2 + 150) << 23) | (q & 0x007fffffu);
    return cv.f;
}

u32 fn_8c0437cc(u32 param_r4, u32 param_r5)
{
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f } };
    u32 r11 = param_r4;
    /* Frame base: r15 after the prologue, i.e. entry r15 (0x8cffe000) - 0x38. */
    u32 sp = 0x8cffe000u - 0x38u;
    u32 base, base2, typ;

    base = rd32(rd32(0x8c0c78a0u) + 0xccu);
    typ = rd32(param_r5);

    if (typ == 1u || typ == 3u) {
        u32 q, a;

        q = rd32(param_r5 + 4u);
        if ((s32)rd32(rd32(q + 0x100u)) < 5) {
            return 0;
        }
        a = rd32(q + 0x108u);
        wr32(sp, a);
        args.r[0] = a;
        args.r[1] = sp + 0x10u;
        tc_call(0x8c0435d4u, &args);
    } else if (typ == 2u) {
        u32 q, rr, t54, m;
        f32 f2, f3, f4, s, f5, f6, f7, f8, f9;

        q = rd32(param_r5 + 4u);
        rr = rd32(q + 0x10cu);
        t54 = rd32(rr + 0x54u);
        if (t54 == 1u || t54 == 2u || t54 == 3u) {
            m = rd32(q + 0x108u);
            f3 = rdf32(m + 0x4cu);
            f2 = rdf32(m + 0x50u);
            f4 = rdf32(m + ((f2 > f3) ? 0x50u : 0x4cu));
            s = fsqrt_f32(f4);
            wrf32(sp + 4u, s);
            wrf32(sp + 12u, s);
            wrf32(sp + 8u, s);

            f7 = rdf32(sp + 4u);
            f9 = rdf32(m + 0x24u) - f7;
            f6 = rdf32(sp + 8u);
            f8 = rdf32(m + 0x28u) - f6;
            f4 = rdf32(sp + 12u);
            f5 = rdf32(m + 0x2cu) - f4;
            wrf32(sp + 0x18u, f5);
            wrf32(sp + 0x14u, f8);
            wrf32(sp + 0x10u, f9);

            f7 = rdf32(sp + 4u);
            f9 = rdf32(m + 0x24u) + f7;
            f6 = rdf32(sp + 8u);
            f8 = rdf32(m + 0x28u) + f6;
            f4 = rdf32(sp + 12u);
            f5 = rdf32(m + 0x2cu) + f4;
            wrf32(sp + 0x24u, f5);
            wrf32(sp + 0x20u, f8);
            wrf32(sp + 0x1cu, f9);
        }
    } else if (typ == 5u) {
        u32 a;

        a = rd32(param_r5 + 4u);
        wr32(sp, a);
        args.r[0] = a;
        args.r[1] = sp + 0x10u;
        tc_call(0x8c0435d4u, &args);
    } else if (typ == 6u) {
        u32 a;

        a = rd32(param_r5 + 4u);
        wr32(sp, a);
        args.r[0] = a + 0xccu;
        args.r[1] = sp + 0x10u;
        tc_call(0x8c0435d4u, &args);
    } else if (typ == 7u) {
        u32 d;

        d = rd32(rd32(param_r5 + 4u) + 0x60u);
        args.r[0] = d + 0x4cu;
        args.r[1] = d + 0xcu;
        args.r[2] = sp + 0x10u;
        tc_call(0x8c043490u, &args);
    } else {
        return 0;
    }

    /* 0x8c043920: range checks on the stored values. */
    if (!(rdf32(base + 0x18u) > rdf32(sp + 0x10u))) return 0;
    if (!(rdf32(base + 0x1cu) > rdf32(sp + 0x14u))) return 0;
    if (!(rdf32(base + 0x20u) > rdf32(sp + 0x18u))) return 0;
    if (!(rdf32(sp + 0x1cu) > rdf32(base + 0xcu))) return 0;
    if (!(rdf32(sp + 0x20u) > rdf32(base + 0x10u))) return 0;
    if (!(rdf32(sp + 0x24u) > rdf32(base + 0x14u))) return 0;

    /* 0x8c043968: min/max of the two boxes, then the callback. */
    {
        f32 f4, f5, f6, f7, f8, f9;

        base2 = rd32(rd32(0x8c0c78a0u) + 0xccu);
        wr32(sp, base2 + 0xcu);
        f9 = rdf32(sp + 0x10u);
        f7 = rdf32(base2 + 0xcu);
        f8 = rdf32(sp + 0x14u);
        if (f7 > f9) {
            f9 = f7;
        }
        f6 = rdf32(base2 + 0x10u);
        f5 = rdf32(sp + 0x18u);
        f4 = rdf32(base2 + 0x14u);
        if (f6 > f8) {
            f8 = f6;
        }
        if (f4 > f5) {
            f5 = f4;
        }
        wrf32(sp + 0x18u, f5);
        wrf32(sp + 0x14u, f8);
        wrf32(sp + 0x10u, f9);
        wr32(sp, base2 + 0x18u);

        f6 = rdf32(base2 + 0x18u);
        f8 = rdf32(sp + 0x1cu);
        f7 = rdf32(base2 + 0x1cu);
        if (f8 > f6) {
            f8 = f6;
        }
        f9 = rdf32(sp + 0x20u);
        f5 = rdf32(sp + 0x24u);
        f4 = rdf32(base2 + 0x20u);
        if (f9 > f7) {
            f9 = f7;
        }
        if (f5 > f4) {
            f5 = f4;
        }
        wrf32(sp + 0x24u, f5);
        wrf32(sp + 0x20u, f9);
        wrf32(sp + 0x1cu, f8);

        args.r[0] = r11;
        args.r[1] = sp + 0x10u;
        tc_call(0x8c0436e8u, &args);
    }

    /* 0x8c0439e4: compare three pairs of words in the caller's block. */
    if (rd32(r11) == rd32(r11 + 0xcu)) return 0;
    if (rd32(r11 + 4u) == rd32(r11 + 0x10u)) return 0;
    return (rd32(r11 + 8u) != rd32(r11 + 0x14u)) ? 1u : 0u;
}
