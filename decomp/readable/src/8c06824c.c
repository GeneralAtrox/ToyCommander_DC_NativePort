#include "game.h"

/* The bits of a float as an integer. */
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }

/* Sine through Lib_MathEvalSine. A non-finite result is passed back unchanged and sets g_errno:
   NaN if it has a mantissa, Inf otherwise. */
f32 sinf(f32 x)
{
    f32 result;
    u32 result_bits;

    result = Lib_MathEvalSine(x);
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
