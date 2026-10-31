#include "game.h"

/* The bits of a float as an integer. */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }

/* Returns the result of the library rounding routine; sets errno when that result is Inf or NaN. */
f32 floorf(f32 x)
{
    f32 result;
    u32 bits;

    result = Lib_F32Truncate(x);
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
