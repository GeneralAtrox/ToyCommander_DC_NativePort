#include "game.h"

/* Writes v * scale to out and returns out. out may be v: all three components are read before any is written. */
Vec3 *Vec3_Scale(Vec3 *out, const Vec3 *v, f32 scale)
{
    f32 x = v->x * scale;
    f32 y = v->y * scale;
    f32 z = v->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
