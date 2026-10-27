#include "game.h"

/* The bit pattern of a float (its sign and exponent are read as integers). */
static u32 float_bits(f32 x)
{
    union { u32 u; f32 f; } v;
    v.f = x;
    return v.u;
}

/* A float stored at a byte offset inside a data object. */
static f32 float_at(const void *base, u32 offset)
{
    return *(const f32 *)((const u8 *)base + offset);
}

/* Horner evaluation: coef[0] is the leading coefficient, coef[1..terms] follow. */
static f32 poly_eval(const f32 *coef, u32 terms, f32 x)
{
    f32 acc = coef[0];
    u32 i;
    for (i = 1u; i <= terms; i++) {
        acc = sh4_fmac(x, acc, coef[i]);
    }
    return acc;
}

/* Classifies the input (sign, zero, infinity, NaN). Finite non-zero inputs go through fn_8c093c84 and a
 * ratio of two polynomials in the squared result; infinity and NaN return a fixed value. */
f32 fn_8c082954(f32 param_fr4)
{
    const u8 *data = (const u8 *)g_strImageDecodeNoName;
    const f32 *poly_b = (const f32 *)((const u8 *)g_ctypeTable + 0x100u);
    const f32 *poly_a = (const f32 *)((const u8 *)g_ctypeTable + 0x110u);
    /* The callee-saved SH-4 registers are restored on return. */
    u32 saved_r10 = sh4_r(10);
    u32 saved_r11 = sh4_r(11);
    u32 saved_r12 = sh4_r(12);
    u32 saved_r13 = sh4_r(13);
    u32 saved_r14 = sh4_r(14);
    u32 param_bits = float_bits(param_fr4);
    u32 cls = 0u;
    f32 result = 0.0f;

    /* cls bits: 8 negative, 4 zero, 2 infinity, 1 NaN */
    if ((param_bits & 0x80000000u) != 0u) {
        cls |= 8u;
    }
    if (param_fr4 == 0.0f) {
        cls |= 4u;
    } else if ((param_bits & 0x7fffffffu) == 0x7f800000u) {
        cls |= 2u;
    } else if ((param_bits & 0x7fffffffu) > 0x7f800000u) {
        cls |= 1u;
    }

    if ((cls & 3u) != 0u) {
        result = float_at(data, 0x58u);
    } else {
        f32 value = param_fr4;
        f32 c_ref = float_at(data, 0x84u);
        u32 status = 0u;
        u32 negate_bits = 0u;
        u32 flip_mask = 1u;
        u32 a_terms = 4u;
        u32 b_terms = 3u;
        f32 res;
        f32 res_sq;
        f32 d;
        f32 dd;

        if ((cls & 8u) != 0u) {
            value = -value;
            negate_bits = 1u;
        }
        sh4_set_r(10, flip_mask);
        sh4_set_r(12, negate_bits);
        sh4_set_r(13, a_terms);
        sh4_set_r(14, b_terms);
        res = fn_8c093c84((u32)(uintptr_t)&status, value, c_ref);
        flip_mask = sh4_r(10);
        negate_bits = sh4_r(12);
        a_terms = sh4_r(13);
        b_terms = sh4_r(14);
        status &= 3u;

        if ((float_bits(res) & 0x7f800000u) != 0u) {
            res_sq = res * res;
            d = c_ref - res;
            dd = d * d;
            if (status == 0u) {
                f32 poly_b_val = poly_eval(poly_b, b_terms, res_sq);
                f32 poly_a_val = poly_eval(poly_a, a_terms, res_sq);
                result = (res * poly_b_val) / poly_a_val;
            } else if (status == 1u) {
                f32 poly_a_val = poly_eval(poly_a, a_terms, dd);
                f32 poly_b_val = poly_eval(poly_b, b_terms, dd);
                result = poly_a_val / (d * poly_b_val);
            } else if (status == 2u) {
                f32 poly_a_val = poly_eval(poly_a, a_terms, res_sq);
                f32 poly_b_val = poly_eval(poly_b, b_terms, res_sq);
                result = poly_a_val / (res * poly_b_val);
                negate_bits += 1u;
            } else {
                f32 poly_b_val = poly_eval(poly_b, b_terms, dd);
                f32 poly_a_val = poly_eval(poly_a, a_terms, dd);
                result = (d * poly_b_val) / poly_a_val;
                negate_bits += 1u;
            }
        } else {
            if (status == 0u) {
                result = float_at(data, 0x5cu);
            } else if (status == 1u) {
                result = float_at(data, 0x64u);
            } else if (status == 2u) {
                result = float_at(data, 0x58u);
            } else {
                result = float_at(data, 0x8cu);
            }
        }
        if ((negate_bits & flip_mask) != 0u) {
            result = -result;
        }
    }

    sh4_set_r(10, saved_r10);
    sh4_set_r(11, saved_r11);
    sh4_set_r(12, saved_r12);
    sh4_set_r(13, saved_r13);
    sh4_set_r(14, saved_r14);
    return result;
}
