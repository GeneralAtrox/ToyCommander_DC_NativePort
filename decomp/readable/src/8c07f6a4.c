#include "game.h"

/* out = a + b, component-wise over three floats. All inputs are read before
   any output is written, so out may alias a or b. */
f32 *Lib_Vec3AddB(f32 *out, const f32 *a, const f32 *b)
{
    f32 sumX = a[0] + b[0];
    f32 sumY = a[1] + b[1];
    f32 sumZ = a[2] + b[2];

    out[2] = sumZ;
    out[1] = sumY;
    out[0] = sumX;
    return out;
}
