#include "game.h"

/* Squared distance between two points. Kept squared so callers can skip the sqrt. */
f32 Vec3_DistanceSq(const Vec3 *a, const Vec3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}
