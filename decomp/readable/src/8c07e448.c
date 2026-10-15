#include "game.h"

/* Copies v to out with each component's sign bit flipped. Works on the raw
   bits so denormals and NaN payloads are preserved exactly. */
f32 *Lib_Vec3Negate(f32 *out, const f32 *v)
{
    const u32 *src = (const u32 *)v;
    u32 *dst = (u32 *)out;
    u32 x = src[0];
    u32 y = src[1];
    u32 z = src[2];

    dst[2] = z ^ 0x80000000u;
    dst[1] = y ^ 0x80000000u;
    dst[0] = x ^ 0x80000000u;

    return out;
}
