#include "game.h"

/* The bits of a float as an integer and back. */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }

/* A float constant in the data block at g_strImageDecodeNoName, read at its byte offset. */
static f32 table_f32(u32 offset)
{
    return *(const f32 *)((const u8 *)g_strImageDecodeNoName + offset);
}

/* Classifies x and computes the value for it. Registers are restored by the caller. */
static f32 eval_input(f32 x)
{
    u32 bits = f2u(x);
    u32 cls = 0;  /* 0x1 NaN, 0x2 infinite, 0x4 zero, 0x8 negative */
    f32 magnitude = 0.0f;
    s32 exponent = 0;
    u32 sign_bit = 0;
    f32 limit = 0.0f;
    f32 base = 0.0f;
    f32 probe = 0.0f;
    f32 denom = 0.0f;
    f32 numer = 0.0f;
    f32 arg = 0.0f;
    f32 result = 0.0f;
    f32 callee_ret = 0.0f;
    u32 status = 0;

    if ((bits & 0x80000000u) != 0) {
        cls |= 0x8u;
    }
    if (x == 0.0f) {
        cls |= 0x4u;
    } else if ((bits & 0x7fffffffu) == 0x7f800000u) {
        cls |= 0x2u;
    } else if (x != x) {
        cls |= 0x1u;
    }
    if ((cls & 0x1u) != 0) {
        return table_f32(0x58);
    }

    magnitude = u2f(bits & 0x7fffffffu);
    exponent = (s32)((bits & 0x7f800000u) >> 23) - 127;
    sign_bit = cls & 0x8u;
    if (exponent >= 32) {
        /* |x| is 2^32 or more, or infinite */
        if (sign_bit != 0) {
            return -table_f32(0x80);
        }
        return table_f32(0x80);
    }
    if ((cls & 0x4u) != 0) {
        return x;
    }

    limit = table_f32(0x64);
    if (limit > magnitude) {
        base = table_f32(0x5c);
        probe = magnitude;
    } else {
        if (limit == magnitude) {
            if (sign_bit != 0) {
                return -table_f32(0x84);
            }
            return table_f32(0x84);
        }
        base = table_f32(0x84);
        probe = (table_f32(0x94) + magnitude) / (limit + magnitude);
    }

    sh4_set_r(13, sign_bit);
    sh4_set_fr(14, base);
    sh4_set_fr(15, probe);
    Lib_MathDivRem(&status, probe, table_f32(0x50));
    sign_bit = sh4_r(13);
    numer = sh4_fr(12);
    base = sh4_fr(14);
    probe = sh4_fr(15);

    denom = table_f32(0x64);
    if (status == 0u) {
        arg = probe;
    } else if (status == 1u || status == 2u) {
        numer = table_f32(0x9c) + probe;
        base = base + table_f32(0x3c);
        sh4_set_r(14, (u32)(uintptr_t)Fn_PolyHorner5);
        sh4_set_fr(12, numer);
        sh4_set_fr(13, denom);
        sh4_set_fr(14, base);
        callee_ret = Lib_FloatScaleByPow2(-2, probe);
        numer = sh4_fr(12);
        denom = sh4_fr(13);
        base = sh4_fr(14);
        denom = denom + callee_ret;
        numer = numer / denom;
        arg = numer;
    } else if (status == 3u || status == 4u) {
        numer = table_f32(0x98) + probe;
        base = base + table_f32(0x40);
        sh4_set_r(14, (u32)(uintptr_t)Fn_PolyHorner5);
        sh4_set_fr(12, numer);
        sh4_set_fr(13, denom);
        sh4_set_fr(14, base);
        callee_ret = Lib_FloatScaleByPow2(-1, probe);
        numer = sh4_fr(12);
        denom = sh4_fr(13);
        base = sh4_fr(14);
        denom = denom + callee_ret;
        numer = numer / denom;
        arg = numer;
    } else if (status == 5u || status == 6u) {
        f32 shifted = probe + table_f32(0x4c);
        denom = sh4_fmac(table_f32(0x48), probe, denom);
        base = base + table_f32(0x44);
        arg = shifted / denom;
    } else if (status == 7u) {
        denom = denom + probe;
        base = base + table_f32(0x84);
        arg = (table_f32(0x94) + probe) / denom;
    } else {
        /* no evaluation for other statuses: the sign-applied constant is the result */
        if (sign_bit != 0) {
            return -table_f32(0x50);
        }
        return table_f32(0x50);
    }

    sh4_set_r(14, (u32)(uintptr_t)Fn_PolyHorner5);
    sh4_set_fr(12, numer);
    sh4_set_fr(13, denom);
    sh4_set_fr(14, base);
    callee_ret = Fn_PolyHorner5(arg);
    sign_bit = sh4_r(13);
    base = sh4_fr(14);
    result = base + callee_ret;
    if (sign_bit != 0) {
        result = -result;
    }
    return result;
}

/* Returns a value for the float x: the sign-aware limit of a function of |x|, with the NaN and
 * huge/infinite special cases. Callee-saved registers keep their entry values. */
f32 Lib_MathAtan(f32 tangent)
{
    u32 saved_r13 = sh4_r(13);
    u32 saved_r14 = sh4_r(14);
    f32 saved_fr12 = sh4_fr(12);
    f32 saved_fr13 = sh4_fr(13);
    f32 saved_fr14 = sh4_fr(14);
    f32 saved_fr15 = sh4_fr(15);
    f32 result = eval_input(tangent);

    sh4_set_r(13, saved_r13);
    sh4_set_r(14, saved_r14);
    sh4_set_fr(12, saved_fr12);
    sh4_set_fr(13, saved_fr13);
    sh4_set_fr(14, saved_fr14);
    sh4_set_fr(15, saved_fr15);
    return result;
}
