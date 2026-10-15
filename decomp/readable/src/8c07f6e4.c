#include "game.h"

/* out = a + scale * b, component-wise over a 3-float vector.
 * All inputs are read before any output is written, so out may alias a or b. */
f32 *Lib_Vec3AddScaledB(f32 *out, const f32 *a, const f32 *b, f32 scale)
{
    f32 a_x = a[0];
    f32 b_x = b[0];
    f32 a_y = a[1];
    f32 b_y = b[1];
    f32 a_z = a[2];
    f32 b_z = b[2];

    out[2] = a_z + scale * b_z;
    out[1] = a_y + scale * b_y;
    out[0] = a_x + scale * b_x;
    return out;
}
