#include "game.h"

/* The bits of a float as an integer and back. */
static u32 f32_bits(f32 value)
{
    union { u32 u; f32 f; } v;
    v.f = value;
    return v.u;
}

static f32 f32_from_bits(u32 bits)
{
    union { u32 u; f32 f; } v;
    v.u = bits;
    return v.f;
}

/* Truncates |x| < 2^32 toward zero (keeping x's sign, so a small negative x gives -0.0);
   larger values, infinities and NaNs are returned as they are. For a negative x that
   differs from the result, the float at 0x8c0a3860 is added to the result. */
f32 fn_8c0827f4(f32 param_fr4)
{
    u32 x_bits = f32_bits(param_fr4);
    u32 sign_bit = x_bits & 0x80000000u;
    u32 exponent = x_bits & 0x7f800000u;
    u32 result_bits = x_bits;
    f32 result = 0.0f;

    if (exponent < 0x4f800000u) {
        u32 truncated = (u32)sh4_ftrc(param_fr4);
        result_bits = f32_bits((f32)(s32)truncated) | sign_bit;
    }
    result = f32_from_bits(result_bits);
    if (sign_bit != 0 && param_fr4 != result) {
        result = *(const f32 *)(g_strImageDecodeNoName + 0x94) + result;
    }
    return result;
}
