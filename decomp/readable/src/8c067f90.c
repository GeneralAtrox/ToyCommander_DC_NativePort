#include "game.h"

/* Arc cosine through the shared math routine; sets g_errno when its result is Inf or NaN. */
f32 Math_Acos(f32 x)
{
    union {
        f32 f;
        u32 u;
    } result;
    u32 bits;

    result.f = acosf(x);
    bits = result.u;
    if ((bits & 0x7f800000) != 0x7f800000) {
        return result.f;
    }

    if ((bits & 0x007fffff) == 0) {
        g_errno = SHC_ERRNO_INF;
    } else {
        g_errno = SHC_ERRNO_NAN;
    }
    return result.f;
}
