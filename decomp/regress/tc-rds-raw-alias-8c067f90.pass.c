#include "game.h"

/* Arc cosine through the shared math routine; sets g_errno when its result is Inf or NaN. The routine is named
 * (acosf) but called by its raw name: game.h keeps fn_8c082720 for it, as its raw arguments map onto acosf's. */
f32 fn_8c067f90(f32 param_fr4)
{
    union {
        f32 f;
        u32 u;
    } result;

    result.f = fn_8c082720(param_fr4);
    if ((result.u & 0x7f800000u) == 0x7f800000u) {
        g_errno = (result.u & 0x007fffffu) == 0 ? 1100 : 1101;
    }
    return result.f;
}
