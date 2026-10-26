#include "game.h"

/* out = a + scale * b, componentwise over the three floats of a vec3. */
f32 *Lib_Vec3AddScaledC(f32 *out, const f32 *a, const f32 *b, f32 scale)
{
    f32 x;
    f32 y;
    f32 z;

    x = sh4_fmac(scale, b[0], a[0]);
    y = sh4_fmac(scale, b[1], a[1]);
    z = sh4_fmac(scale, b[2], a[2]);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    return out;
}
