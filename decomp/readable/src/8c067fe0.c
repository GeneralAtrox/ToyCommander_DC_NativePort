#include "game.h"

/* atan2 through atan2f. An Inf or NaN result sets g_errno. */
f32 Math_Atan2(f32 y, f32 x)
{
    f32 angle;
    u32 bits;

    angle = atan2f(y, x);
    bits = *(u32 *)&angle;
    if ((bits & 0x7f800000u) == 0x7f800000u) {
        if ((bits & 0x007fffffu) == 0) {
            g_errno = SHC_ERRNO_INF;
        } else {
            g_errno = SHC_ERRNO_NAN;
        }
    }
    return angle;
}
