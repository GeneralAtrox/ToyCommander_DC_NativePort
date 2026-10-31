#include "game.h"

/* The bits of a float as an integer and back. */
static u32 float_to_bits(f32 x)
{
    union { u32 u; f32 f; } v;
    v.f = x;
    return v.u;
}

static f32 bits_to_float(u32 bits)
{
    union { u32 u; f32 f; } v;
    v.u = bits;
    return v.f;
}

/* A float constant stored in the read-only data at byte offset 'offset' of g_strImageDecodeNoName. */
static f32 image_float(u32 offset)
{
    return *(const f32 *)((const u8 *)g_strImageDecodeNoName + offset);
}

/* Scales x by 2^param_r4 by adding param_r4 to its exponent. When the exponent leaves the normal range,
 * the result is one of the constants: NaN and infinity give their own, zero and denormals give the
 * constant of their sign. */
f32 Lib_FloatScaleByPow2(s32 powerOfTwo, f32 value)
{
    u32 saved_r14 = sh4_r(14);
    u32 bits = float_to_bits(value);
    u32 sign = bits & 0x80000000u;
    u32 exponent = bits & 0x7f800000u;
    u32 mantissa = bits & 0x007fffffu;
    f32 result;

    if (exponent == 0x7f800000u) {
        if (mantissa != 0) {
            result = image_float(0x58);
        } else if (sign != 0) {
            result = image_float(0x90);
        } else {
            result = image_float(0x60);
        }
    } else if (exponent == 0) {
        if (sign != 0) {
            result = image_float(0x8c);
        } else {
            result = image_float(0x5c);
        }
    } else {
        u32 new_exponent = (exponent >> 23) + (u32)powerOfTwo;

        if ((s32)new_exponent > 0 && (s32)new_exponent < 255) {
            result = bits_to_float(sign | (new_exponent << 23) | mantissa);
        } else if (powerOfTwo >= 0) {
            if (sign != 0) {
                result = image_float(0x90);
            } else {
                result = image_float(0x60);
            }
        } else if (sign != 0) {
            result = image_float(0x8c);
        } else {
            result = image_float(0x5c);
        }
    }
    sh4_set_r(14, saved_r14);
    return result;
}
