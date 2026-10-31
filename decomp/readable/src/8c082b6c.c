#include "game.h"

/* The bits of a float as an integer (a union copy, no arithmetic). */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }

/* Returns the result of Lib_EvalCos unchanged; an Inf or NaN result sets g_errno. */
f32 cosf(f32 x)
{
    f32 result;
    u32 bits;

    result = Lib_EvalCos(x);
    bits = f2u(result);
    if ((bits & 0x7f800000u) == 0x7f800000u) {
        if ((bits & 0x007fffffu) != 0) {
            g_errno = SHC_ERRNO_NAN;
        } else {
            g_errno = SHC_ERRNO_INF;
        }
    }
    return result;
}
