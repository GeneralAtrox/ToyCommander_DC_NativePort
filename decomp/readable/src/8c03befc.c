#include "game.h"

/* Multiplies each component of *v by s and stores the result in *out. Returns out. */
Vec3 *K11Math_Scale(Vec3 *out, const Vec3 *v, f32 s)
{
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    out->x = x * s;
    out->y = y * s;
    out->z = z * s;
    return out;
}
