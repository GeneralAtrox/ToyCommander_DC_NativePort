#include "game.h"

/* out = a - b, component-wise. All reads happen before any write, so out may alias a or b. */
f32 *Lib_Vec3SubC(f32 *out, const f32 *a, const f32 *b)
{
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    f32 dz = a[2] - b[2];

    out[2] = dz;
    out[1] = dy;
    out[0] = dx;

    return out;
}
