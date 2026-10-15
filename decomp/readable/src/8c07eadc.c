#include "game.h"

/* Returns 1 when two bounding spheres overlap (or touch, within a small tolerance), else 0.
 * Compares the squared centre distance with the squared sum of the radii. */
u32 Lib_SphereOverlap(const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB)
{
    f32 distSq;
    f32 radiusSum;
    f32 limitSq;

    distSq = Vec3_DistanceSq((const Vec3 *)centerB, (const Vec3 *)centerA);
    radiusSum = radiusA + radiusB;
    limitSq = radiusSum * radiusSum + 0.0001f;
    if (distSq > limitSq) {
        return 0u;
    }
    return 1u;
}
