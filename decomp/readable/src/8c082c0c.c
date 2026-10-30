#include "game.h"

/* The bits of a float as an integer. */
static u32 f2u(f32 value)
{
    union { u32 u; f32 f; } v;
    v.f = value;
    return v.u;
}

/* Calls the worker, then records errno 1100 (Inf) or 1101 (NaN) when the result is not finite. */
f32 powf(f32 x, f32 y)
{
    u32 result_bits;
    f32 result;

    fn_8c093e94(x, y);
    result = sh4_fr(0);
    result_bits = f2u(result);
    if ((result_bits & 0x7f800000u) == 0x7f800000u) {
        if ((result_bits & 0x007fffffu) != 0) {
            g_errno = SHC_ERRNO_NAN;
        } else {
            g_errno = SHC_ERRNO_INF;
        }
    }
    return result;
}
