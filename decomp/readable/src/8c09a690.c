#include "game.h"

/* The bits of a float as an integer and back. */
static u32 f2u(f32 x) { union { f32 f; u32 u; } v; v.f = x; return v.u; }
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

/* Float constants of the two read-only tables, by byte offset from the table start. */
static f32 str_const(u32 offset) { return *(const f32 *)(const void *)((const u8 *)g_strImageDecodeNoName + offset); }
static f32 huge_const(u32 offset) { return *(const f32 *)(const void *)((const u8 *)g_hugeVal + offset); }

/* Zero, infinity, NaN and negative inputs return table constants. A positive finite input is split into an
 * exponent and a mantissa in [1, 2), and the mantissa goes through a 7-term polynomial. */
f32 fn_8c09a690(f32 param_fr4)
{
    u32 bits = f2u(param_fr4);
    s32 exponent;
    f32 mantissa, ratio, ratio_sq, poly, log_scale, exp_term;
    u32 i;
    int is_neg = (bits & 0x80000000u) != 0;
    int is_zero = (param_fr4 == 0.0f);
    int is_inf = !is_zero && (bits & 0x7fffffffu) == 0x7f800000u;
    int is_nan = !is_zero && !is_inf && (param_fr4 != param_fr4);

    if (is_nan) {
        return str_const(0x58u);
    }
    if (is_zero) {
        return str_const(0x90u);
    }
    if (is_neg) {
        return str_const(0x58u);
    }
    if (is_inf) {
        return str_const(0x60u);
    }
    if (param_fr4 == str_const(0x64u)) {
        return str_const(0x5cu);
    }

    mantissa = u2f((bits & 0x807fffffu) | 0x3f800000u);
    exponent = (s32)((bits & 0x7f800000u) >> 23) - 127;
    log_scale = str_const(0x88u);
    ratio = (huge_const(0x208u) + mantissa) / (huge_const(0x204u) + mantissa);
    exp_term = ((f32)exponent + str_const(0x68u)) * log_scale;
    ratio_sq = ratio * ratio;
    poly = huge_const(0x20cu);
    for (i = 0; i < 7u; i++) {
        poly = sh4_fmac(ratio_sq, poly, huge_const(0x210u + 4u * i));
    }
    return exp_term + ratio * poly;
}
