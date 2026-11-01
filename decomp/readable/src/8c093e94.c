#include "game.h"

/* Float classes (classify_float). */
enum {
    POW_CLASS_NAN = 0x1,
    POW_CLASS_INF = 0x2,
    POW_CLASS_ZERO = 0x4,
    POW_CLASS_NEG = 0x8
};

/* IEEE single-precision bit patterns. */
enum {
    FLOAT_EXP_MASK = 0x7f800000,
    FLOAT_ABS_MASK = 0x7fffffff,
    FLOAT_BITS_2POW32 = 0x4f800000 /* 2^32 */
};

static u32 float_bits(f32 value)
{
    union { u32 u; f32 f; } v;
    v.f = value;
    return v.u;
}

static f32 bits_float(u32 bits)
{
    union { u32 u; f32 f; } v;
    v.u = bits;
    return v.f;
}

/* Classify a float: sign bit, then zero, infinity or NaN. */
static u32 classify_float(f32 value)
{
    u32 flags = 0;

    if ((s32)float_bits(value) < 0) {
        flags = POW_CLASS_NEG;
    }
    if (value == 0.0f) {
        flags |= POW_CLASS_ZERO;
    } else if ((float_bits(value) & FLOAT_ABS_MASK) == FLOAT_EXP_MASK) {
        flags |= POW_CLASS_INF;
    } else if (value != value) {
        flags |= POW_CLASS_NAN;
    }
    return flags;
}

/* Truncate toward zero, keeping the sign (values too big to have a fraction are returned as is). */
static f32 truncate_float(f32 value)
{
    u32 bits = float_bits(value);
    u32 sign = bits & 0x80000000u;

    if ((s32)(bits & FLOAT_EXP_MASK) < (s32)FLOAT_BITS_2POW32) {
        bits = float_bits((f32)sh4_ftrc(value));
    }
    return bits_float(bits | sign);
}

static f32 pow_compute(f32 base, f32 exponent)
{
    u32 baseClass = classify_float(base);
    u32 expClass = classify_float(exponent);
    f32 logValue;
    f32 result;
    f32 half;

    if ((baseClass | expClass) & POW_CLASS_NAN) {
        return g_libmConsts[7];
    }
    if (baseClass & POW_CLASS_ZERO) {
        if (expClass & (POW_CLASS_ZERO | POW_CLASS_NEG)) {
            return g_libmConsts[7];
        }
        return g_libmConsts[8];
    }
    if (expClass & POW_CLASS_ZERO) {
        return g_libmConsts[10];
    }
    if ((baseClass & POW_CLASS_NEG) == 0) {
        sh4_set_r(12, FLOAT_EXP_MASK);
        sh4_set_r(13, baseClass);
        sh4_set_r(14, expClass);
        sh4_set_fr(14, base);
        sh4_set_fr(15, exponent);
        logValue = Lib_ComputeLog(base);
        exponent = sh4_fr(15);
        return Lib_MathEvalCosPi(logValue * exponent);
    }

    /* Negative base: only defined for integral exponents. */
    if (truncate_float(exponent) != exponent || (expClass & POW_CLASS_INF) != 0) {
        return g_libmConsts[7];
    }
    base = -base;
    sh4_set_r(12, FLOAT_EXP_MASK);
    sh4_set_r(13, baseClass);
    sh4_set_r(14, expClass);
    sh4_set_fr(14, base);
    sh4_set_fr(15, exponent);
    logValue = Lib_ComputeLog(base);
    exponent = sh4_fr(15);
    result = Lib_MathEvalCosPi(logValue * exponent);
    exponent = sh4_fr(15);
    sh4_set_fr(14, result);
    half = Lib_FloatScaleByPow2(-1, exponent);
    result = sh4_fr(14);
    /* Odd exponent: the result is negative. */
    if (truncate_float(half) != half) {
        result = -result;
    }
    return result;
}

/* powf: base raised to exponent, with the special cases for zero, infinity, NaN and negative bases. */
f32 Lib_MathPow(f32 base, f32 exponent)
{
    u32 savedR12 = sh4_r(12);
    u32 savedR13 = sh4_r(13);
    u32 savedR14 = sh4_r(14);
    f32 savedFr14 = sh4_fr(14);
    f32 savedFr15 = sh4_fr(15);
    f32 result = pow_compute(base, exponent);

    sh4_set_r(12, savedR12);
    sh4_set_r(13, savedR13);
    sh4_set_r(14, savedR14);
    sh4_set_fr(14, savedFr14);
    sh4_set_fr(15, savedFr15);
    return result;
}
