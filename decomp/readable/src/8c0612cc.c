#include "game.h"

/* Dot product of two Vec3. The w terms are zero, and adding them still matters: it turns a -0 sum into +0. */
f32 Vec3_Dot(const Vec3 *a, const Vec3 *b)
{
    f32 xy;
    f32 xyz;

    xy = a->x * b->x + a->y * b->y;
    xyz = xy + a->z * b->z;
    return xyz + 0.0f;
}
