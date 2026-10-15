#include "game.h"

/* a += b * s, component-wise. Returns a. */
Vec3 *K10Math_AddScaled(Vec3 *a, const Vec3 *b, f32 s)
{
    a->x = s * b->x + a->x;
    a->y = s * b->y + a->y;
    a->z = s * b->z + a->z;
    return a;
}
