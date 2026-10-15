#include "game.h"

/* Tests whether point p lies inside the bounding sphere of bound, which is relative to origin.
 * Returns 1 when p is within the radius, 0 otherwise. */
s32 Shape_BoundContainsPoint(const Vec3 *p, const Vec3 *origin, const ShapeBound *bound)
{
    Vec3 center;
    f32 radius;
    f32 dist_sq;

    center.x = bound->center.x + origin->x;
    center.y = bound->center.y + origin->y;
    center.z = bound->center.z + origin->z;
    radius = bound->radius;

    dist_sq = Vec3_DistanceSq(p, &center);
    if (dist_sq > radius * radius) {
        return 0;
    }
    return 1;
}
