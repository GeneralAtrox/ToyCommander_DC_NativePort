#include "game.h"

// out = a + b * scale, component-wise over a 3-float vector. All six inputs are read
// before anything is written, so out may alias a or b.
f32 *Lib_Vec3AddScaled(f32 *out, const f32 *a, const f32 *b, f32 scale)
{
    f32 a_x = a[0];
    f32 a_y = a[1];
    f32 a_z = a[2];
    f32 b_x = b[0];
    f32 b_y = b[1];
    f32 b_z = b[2];

    out[0] = sh4_fmac(scale, b_x, a_x);
    out[1] = sh4_fmac(scale, b_y, a_y);
    out[2] = sh4_fmac(scale, b_z, a_z);
    return out;
}
