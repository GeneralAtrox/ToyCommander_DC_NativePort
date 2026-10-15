#include "game.h"

/* out = a x b. All inputs are read before out is written, so out may alias a or b. */
f32 *Lib_Vec3CrossC(f32 *out, const f32 *a, const f32 *b)
{
    f32 ax = a[0];
    f32 ay = a[1];
    f32 az = a[2];
    f32 bx = b[0];
    f32 by = b[1];
    f32 bz = b[2];

    out[0] = ay * bz - az * by;
    out[1] = az * bx - ax * bz;
    out[2] = ax * by - ay * bx;
    return out;
}
