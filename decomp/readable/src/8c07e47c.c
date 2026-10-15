#include "game.h"

/* out = a - b, component-wise on a 3-float vector. All inputs are read before
   any output is written, so out may alias a or b. */
f32 *Lib_Vec3Sub(f32 *out, const f32 *a, const f32 *b)
{
    f32 dx;
    f32 dy;
    f32 dz;

    dx = a[0] - b[0];
    dy = a[1] - b[1];
    dz = a[2] - b[2];

    out[2] = dz;
    out[1] = dy;
    out[0] = dx;
    return out;
}
