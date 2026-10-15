#include "game.h"

/* Writes v scaled by scale into out (three floats) and returns out. */
f32 *Lib_Vec3ScaleB(f32 *out, const f32 *v, f32 scale)
{
    f32 x = v[0] * scale;
    f32 y = v[1] * scale;
    f32 z = v[2] * scale;

    out[2] = z;
    out[1] = y;
    out[0] = x;
    return out;
}
