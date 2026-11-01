#include "game.h"

/* powf: Lib_MathPow, setting errno when the result is NaN or infinite. */
f32 powf(f32 x, f32 y)
{
    union { f32 f; u32 bits; } result;

    result.f = Lib_MathPow(x, y);
    if ((result.bits & 0x7f800000u) == 0x7f800000u) {
        if ((result.bits & 0x007fffffu) != 0) {
            g_errno = SHC_ERRNO_NAN;
        } else {
            g_errno = SHC_ERRNO_INF;
        }
    }
    return result.f;
}
