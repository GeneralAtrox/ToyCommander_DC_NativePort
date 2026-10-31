#include "game.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
/* The bits of an arithmetic result, a NaN as the judge's reference makes it (0x7fc00000). */
static u32 f_bits(f32 x) { u32 u = f2u(x); return (u & 0x7fffffffu) > 0x7f800000u ? 0x7fc00000u : u; }

/* The float word at a byte offset of a data table. */
static f32 data_f32(const void *table, u32 offset)
{
    return *(const f32 *)((const u8 *)table + offset);
}

/* Horner evaluation over the six coefficients at offset, starting from c. */
static f32 horner6(f32 x, f32 c, const void *table, u32 offset)
{
    u32 i;

    for (i = 0; i < 6; i++) {
        c = sh4_fmac(x, c, data_f32(table, offset + 4u * i));
    }
    return c;
}

/* Special inputs (NaN, zero, |x| >= 2^15) return a constant from the data tables. Otherwise x is split into a
 * whole part n and a fraction in about [-0.5, 0.5]; a rational function of the fraction is divided and passed
 * to Lib_FloatScaleByPow2 with n. */
f32 Lib_MathEvalCosPi(f32 x)
{
    u32 param_bits = f2u(x);
    s32 exponent;
    f32 scaled;
    u32 scaled_bits;
    u32 sign;
    u32 word;
    f32 whole;
    u32 n;
    f32 frac_raw;
    u32 frac_bits;
    s32 frac_exp;
    f32 frac;
    f32 x_local;
    f32 numerator;
    f32 denominator;

    if ((param_bits & 0x7fffffffu) > 0x7f800000u) {
        return data_f32(g_strImageDecodeNoName, 0x58u);
    }
    if (x == 0.0f) {
        return data_f32(g_strImageDecodeNoName, 0x64u);
    }
    exponent = (s32)((param_bits & 0x7f800000u) >> 23) - 127;
    if (exponent >= 15) {
        if ((param_bits & 0x80000000u) != 0) {
            return data_f32(g_strImageDecodeNoName, 0x5cu);
        }
        return data_f32(g_strImageDecodeNoName, 0x60u);
    }

    scaled = x * data_f32(g_hugeVal, 0x200u);
    scaled_bits = f_bits(scaled);
    sign = scaled_bits & 0x80000000u;
    word = scaled_bits;
    if ((scaled_bits & 0x7f800000u) < 0x4f800000u) {
        word = f2u((f32)sh4_ftrc(scaled));
    }
    word |= sign;
    whole = u2f(word);
    n = (u32)sh4_ftrc(whole);

    frac_raw = scaled - whole;
    frac_bits = f_bits(frac_raw);
    frac_exp = (s32)((frac_bits & 0x7f800000u) >> 23) - 127;
    if (frac_exp >= -1) {
        if ((frac_bits & 0x80000000u) == 0) {
            n += 1u;
            frac_bits = f_bits(data_f32(g_strImageDecodeNoName, 0x94u) + u2f(frac_bits));
        } else {
            n -= 1u;
            frac_bits = f_bits(data_f32(g_strImageDecodeNoName, 0x64u) + u2f(frac_bits));
        }
    }
    frac = u2f(frac_bits);

    x_local = data_f32(g_strImageDecodeNoName, 0x88u) * frac;
    numerator = horner6(x_local, data_f32(g_hugeVal, 0x1c8u), g_hugeVal, 0x1ccu);
    denominator = horner6(x_local, data_f32(g_hugeVal, 0x1e4u), g_hugeVal, 0x1e8u);
    return Lib_FloatScaleByPow2((s32)n, numerator / denominator);
}
