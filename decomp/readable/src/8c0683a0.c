#include "game.h"

/* The bits of a float as an integer and back. */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

/* Returns Lib_MathTanEval(x) unchanged; sets g_errno when that result is Inf or NaN. */
f32 tanf(f32 x)
{
    u32 bits;

    bits = f2u(Lib_MathTanEval(x));
    if ((bits & 0x7f800000u) == 0x7f800000u) {
        if ((bits & 0x007fffffu) != 0) {
            g_errno = SHC_ERRNO_NAN;
        } else {
            g_errno = SHC_ERRNO_INF;
        }
    }
    return u2f(bits);
}
