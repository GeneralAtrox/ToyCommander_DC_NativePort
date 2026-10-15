#include "game.h"

/* out = a + b for 3-component float vectors; returns out.
 * All inputs are read before any output is written, so out may alias a or b. */
f32 *Lib_Vec3AddC(f32 *out, const f32 *a, const f32 *b)
{
    f32 x;
    f32 y;
    f32 z;

    x = a[0] + b[0];
    y = a[1] + b[1];
    z = a[2] + b[2];

    out[0] = x;
    out[1] = y;
    out[2] = z;
    return out;
}
