#include "game.h"

/* out = a + scale * b, component-wise over a 3-float vector.
 * All inputs are read before any output is written, so out may alias a or b. */
f32 *Lib_Vec3AddScaledB(f32 *out, const f32 *a, const f32 *b, f32 scale)
{
    f32 x = sh4_fmac(scale, b[0], a[0]);
    f32 y = sh4_fmac(scale, b[1], a[1]);
    f32 z = sh4_fmac(scale, b[2], a[2]);

    out[0] = x;
    out[1] = y;
    out[2] = z;
    return out;
}
