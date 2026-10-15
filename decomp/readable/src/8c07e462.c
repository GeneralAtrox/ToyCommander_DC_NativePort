#include "game.h"

/* Writes v scaled by scale into out (three floats) and returns out.
   All three inputs are read before any output is written, so out may alias v. */
f32 *Lib_Vec3Scale(f32 *out, const f32 *v, f32 scale)
{
    f32 x = v[0] * scale;
    f32 y = v[1] * scale;
    f32 z = v[2] * scale;

    out[0] = x;
    out[1] = y;
    out[2] = z;
    return out;
}
