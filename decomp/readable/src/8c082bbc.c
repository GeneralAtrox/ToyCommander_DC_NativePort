#include "game.h"

/* The bits of a float as an integer and back (moves only, no arithmetic). */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

/* Returns the base-10 log of x; if the result is Inf or NaN, records the error in g_errno. */
f32 log10f(f32 x)
{
    u32 bits;

    bits = f2u(Lib_StreamScaledFloat(x));
    if ((bits & 0x7f800000u) == 0x7f800000u) {
        if ((bits & 0x007fffffu) != 0) {
            g_errno = SHC_ERRNO_NAN;
        } else {
            g_errno = SHC_ERRNO_INF;
        }
    }
    return u2f(bits);
}
