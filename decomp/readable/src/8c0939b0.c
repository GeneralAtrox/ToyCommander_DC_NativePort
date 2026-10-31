#include "game.h"

/* The bits of a float as an integer, and back (register moves, no arithmetic). */
static u32 f32_bits(f32 x)
{
    union { u32 u; f32 f; } v;
    v.f = x;
    return v.u;
}

static f32 bits_f32(u32 x)
{
    union { u32 u; f32 f; } v;
    v.u = x;
    return v.f;
}

/* Float constant stored in the image-decode data block at a byte offset. */
static f32 image_const(u32 offset)
{
    const f32 *value = (const f32 *)((const u8 *)g_strImageDecodeNoName + offset);
    return *value;
}

/* Clamps a signed value against a table threshold; both branches feed the two helper callees. */
static f32 scale_param(f32 param_fr4)
{
    u32 bits = f32_bits(param_fr4);
    f32 magnitude = bits_f32(bits & 0x7fffffffu);
    f32 threshold = 0.0f;
    f32 root = 0.0f;
    f32 ratio = 0.0f;
    f32 scaled = 0.0f;

    if (param_fr4 != param_fr4) {
        return image_const(0x58u);
    }
    threshold = image_const(0x64u);
    if (magnitude > threshold) {
        return image_const(0x58u);
    }
    if (magnitude == threshold) {
        if ((bits & 0x80000000u) != 0) {
            return -image_const(0x80u);
        }
        return image_const(0x80u);
    }
    if (param_fr4 == 0.0f) {
        return param_fr4;
    }

    root = sh4_fsqrt_rm(threshold - (param_fr4 * param_fr4));
    if (image_const(0x68u) > magnitude) {
        ratio = param_fr4 / (threshold + root);
    } else {
        ratio = (threshold - root) / param_fr4;
    }

    sh4_set_fr(15, ratio);
    scaled = Lib_MathAtan(ratio);
    return Lib_FloatScaleByPow2(1, scaled);
}

/* Computes the scaled value and restores the caller's fr15 on the way out. */
f32 Lib_ComputeAsin(f32 sineValue)
{
    f32 entry_fr15 = sh4_fr(15);
    f32 result = scale_param(sineValue);

    sh4_set_fr(15, entry_fr15);
    return result;
}
