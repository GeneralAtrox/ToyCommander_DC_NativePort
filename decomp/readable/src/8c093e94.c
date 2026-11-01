#include "game.h"

static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

/* A float from the library's constants beside g_strImageDecodeNoName. */
static f32 data_f32(const void *table, u32 offset)
{
    return *(const f32 *)((const u8 *)table + offset);
}

/* Flags of a float: 1 = NaN, 2 = infinity, 4 = zero, 8 = sign bit set. */
static u32 classifyFloat(f32 x)
{
    u32 bits = f2u(x);
    u32 flags = 0u;

    if ((bits & 0x80000000u) != 0u) {
        flags |= 8u;
    }
    if (x == 0.0f) {
        flags |= 4u;
    } else if ((bits & 0x7fffffffu) == 0x7f800000u) {
        flags |= 2u;
    } else if ((bits & 0x7fffffffu) > 0x7f800000u) {
        flags |= 1u;
    }
    return flags;
}

/* x truncated to an integer (when its exponent is small enough), with x's sign kept. */
static f32 truncateKeepSign(f32 x)
{
    u32 bits = f2u(x);
    u32 sign = bits & 0x80000000u;

    if ((s32)(bits & 0x7f800000u) < (s32)0x4f800000u) {
        bits = f2u((f32)(s32)sh4_ftrc(x));
    }
    return u2f(bits | sign);
}

/* Calls Lib_ComputeLog on x, then Lib_MathEvalCosPi on that result times param_fr5. Returns the second result. */
static f32 callScaled(f32 x, f32 param_fr5, u32 flags4, u32 flags5)
{
    f32 base;
    f32 scale;

    sh4_set_r(12, 0x7f800000u);
    sh4_set_r(13, flags4);
    sh4_set_r(14, flags5);
    sh4_set_fr(VACC_X, x);
    sh4_set_fr(15, param_fr5);
    base = Lib_ComputeLog(x);
    scale = sh4_fr(15);
    return Lib_MathEvalCosPi(base * scale);
}

/* Negative param_fr4: only a whole exponent has a result, the scaled call on -param_fr4, negated when the
 * exponent is odd (half of it, through Lib_FloatScaleByPow2, is not whole). */
static f32 callNegative(f32 param_fr4, f32 param_fr5, u32 flags4, u32 flags5)
{
    f32 result;
    f32 half;

    if (truncateKeepSign(param_fr5) != param_fr5 || (flags5 & 2u) != 0u) {
        return data_f32(g_strImageDecodeNoName, 0x58u);
    }
    result = callScaled(-param_fr4, param_fr5, flags4, flags5);
    sh4_set_fr(VACC_X, result);
    half = Lib_FloatScaleByPow2(-1, sh4_fr(15));
    if (truncateKeepSign(half) != half) {
        result = -result;
    }
    return result;
}

/* base to the power exponent, returned in FR0: the library's constants for a NaN or a zero input, otherwise through
 * the callees. The registers r12..r14 and fr14, fr15 are restored at the end. */
f32 Lib_MathPow(f32 base, f32 exponent)
{
    u32 entryR12 = sh4_r(12);
    u32 entryR13 = sh4_r(13);
    u32 entryR14 = sh4_r(14);
    f32 entryFr14 = sh4_fr(VACC_X);
    f32 entryFr15 = sh4_fr(15);
    u32 flags4 = classifyFloat(base);
    u32 flags5 = classifyFloat(exponent);
    f32 result;

    if (((flags4 | flags5) & 1u) != 0u) {
        result = data_f32(g_strImageDecodeNoName, 0x58u);
    } else if ((flags4 & 4u) != 0u) {
        result = data_f32(g_strImageDecodeNoName, (flags5 & 12u) == 0u ? 0x5cu : 0x58u);
    } else if ((flags5 & 4u) != 0u) {
        result = data_f32(g_strImageDecodeNoName, 0x64u);
    } else if ((flags4 & 8u) == 0u) {
        result = callScaled(base, exponent, flags4, flags5);
    } else {
        result = callNegative(base, exponent, flags4, flags5);
    }

    sh4_set_r(12, entryR12);
    sh4_set_r(13, entryR13);
    sh4_set_r(14, entryR14);
    sh4_set_fr(VACC_X, entryFr14);
    sh4_set_fr(15, entryFr15);
    return result;
}
