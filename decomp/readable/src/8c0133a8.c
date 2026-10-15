#include "game.h"

/* Writes v * s into out and returns out. All three inputs are read before any output is written, so out may alias v. */
Vec3 *K10Math_Scale(Vec3 *out, const Vec3 *v, f32 s)
{
    f32 x = v->x * s;
    f32 y = v->y * s;
    f32 z = v->z * s;

    out->z = z;
    out->y = y;
    out->x = x;
    return out;
}
