#include "game.h"

/* Reinterpret float bits as an integer and back. No arithmetic, so denormal bit patterns pass through unchanged. */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

/* Returns fn_8c082794's result; sets g_errno when that result is Inf or NaN. */
f32 ceilf(f32 x)
{
    u32 result_bits;

    result_bits = f2u(fn_8c082794(x));
    if ((result_bits & 0x7f800000u) == 0x7f800000u) {
        if ((result_bits & 0x007fffffu) != 0) {
            g_errno = SHC_ERRNO_NAN;
        } else {
            g_errno = SHC_ERRNO_INF;
        }
    }
    return u2f(result_bits);
}
