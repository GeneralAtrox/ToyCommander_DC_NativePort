#include "game.h"

/* Squared distance between two points. Kept squared so callers can skip the sqrt. */
f32 Vec3_DistanceSq(const Vec3 *a, const Vec3 *b)
{
    f32 delta[4];

    delta[0] = a->x - b->x;
    delta[1] = a->y - b->y;
    delta[2] = a->z - b->z;
    delta[3] = 0.0f;
    return sh4_fipr(delta, delta);
}
