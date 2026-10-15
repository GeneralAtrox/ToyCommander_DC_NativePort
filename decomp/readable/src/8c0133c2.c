#include "game.h"

/* a -= b, component-wise; returns a. All inputs are read before any store, so a and b may overlap. */
Vec3 *K10Math_SubFrom(Vec3 *a, const Vec3 *b)
{
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 by = b->y;
    f32 bz = b->z;

    a->x = ax - bx;
    a->y = ay - by;
    a->z = az - bz;
    return a;
}
