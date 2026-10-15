#include "game.h"

/* Writes v * scale into out (x, y, z) and returns out. */
f32 *Lib_Vec3ScaleC(f32 *out, const f32 *v, f32 scale)
{
    f32 x;
    f32 y;
    f32 z;

    x = v[0] * scale;
    y = v[1] * scale;
    z = v[2] * scale;
    out[0] = x;
    out[1] = y;
    out[2] = z;
    return out;
}
