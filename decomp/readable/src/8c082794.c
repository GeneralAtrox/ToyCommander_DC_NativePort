#include "game.h"

/* The bits of a float as an integer, and back. */
static u32 float_bits(f32 x)
{
    union { u32 u; f32 f; } v;
    v.f = x;
    return v.u;
}

static f32 bits_float(u32 bits)
{
    union { u32 u; f32 f; } v;
    v.u = bits;
    return v.f;
}

/* Rounds a float toward zero to a whole number, keeping its sign, when its magnitude is below 2^32; larger values,
 * infinities and NaNs pass through unchanged. A non-negative result that differs from the argument is then offset
 * by a float stored 0x64 bytes past g_strImageDecodeNoName. */
f32 fn_8c082794(f32 param_fr4)
{
    u32 param_bits = float_bits(param_fr4);
    u32 sign_bits = param_bits & 0x80000000u;
    f32 result = param_fr4;

    if ((param_bits & 0x7f800000u) < 0x4f800000u) {
        f32 truncated = (f32)sh4_ftrc(param_fr4);
        result = bits_float(float_bits(truncated) | sign_bits);
    }
    if (sign_bits == 0 && result != param_fr4) {
        f32 offset = *(const f32 *)((const u8 *)g_strImageDecodeNoName + 0x64);
        result = offset + result;
    }
    return result;
}
