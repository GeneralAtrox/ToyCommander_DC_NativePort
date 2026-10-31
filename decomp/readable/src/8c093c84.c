#include "game.h"

/* The bits of a float as an integer and back (moves only, no arithmetic). */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

/* Divides |a| by |b| and stores the truncated quotient at *param_r4 (as an integer). Returns the remainder
 * |a| - q * |b| with the sign of a. Non-finite a, NaN b or zero b store 0 and return the constant from
 * g_strImageDecodeNoName; infinite b stores 0 and returns a. */
f32 Lib_MathDivRem(void *quotientOut, f32 dividend, f32 divisor)
{
    u32 param_r4 = (u32)(uintptr_t)quotientOut;
    s32 *quotient_out = (s32 *)(uintptr_t)param_r4;
    u32 bits_a = f2u(dividend);
    u32 bits_b = f2u(divisor);
    u32 sign_a = bits_a & 0x80000000u;
    f32 abs_a = u2f(bits_a & 0x7fffffffu);
    f32 abs_b = u2f(bits_b & 0x7fffffffu);
    f32 quotient;
    f32 whole;
    s32 n;
    f32 rest;

    if ((bits_a & 0x7f800000u) == 0x7f800000u ||
        ((bits_b & 0x7f800000u) == 0x7f800000u && (bits_b & 0x007fffffu) != 0u) ||
        divisor == 0.0f) {
        *quotient_out = 0;
        return *(const f32 *)((const u8 *)g_strImageDecodeNoName + 0x58);
    }
    if ((bits_b & 0x7f800000u) == 0x7f800000u) {
        *quotient_out = 0;
        return dividend;
    }

    quotient = abs_a / abs_b;
    whole = quotient;
    if ((f2u(quotient) & 0x7f800000u) < 0x4f800000u) {
        whole = (f32)(s32)sh4_ftrc(quotient);
    }
    if (whole > 2147483648.0f) {
        whole = whole - 4294967296.0f;
    }

    n = (s32)sh4_ftrc(whole);
    *quotient_out = n;

    rest = (f32)n;
    if (n < 0) {
        rest = rest + 4294967296.0f;
    }
    rest = abs_a - rest * abs_b;
    return u2f(f2u(rest) | sign_a);
}
