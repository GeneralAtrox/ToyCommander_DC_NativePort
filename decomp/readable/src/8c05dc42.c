#include "game.h"

/* Tests a ray (origin, dir) against a bounding sphere. *disc receives radius^2 - |center - origin|^2. When the
 * origin is outside the sphere, *t_closest gets the ray's closest approach along dir and *disc the same
 * test again at that point. Returns 1 when the ray can reach the sphere. */
s32 Shape_RayNearBound(const Vec3 *origin, const Vec3 *dir, const ShapeBound *bound, f32 *t_closest, f32 *disc)
{
    Vec3 to_center;
    f32 radius = bound->radius;
    f32 dist_sq;
    f32 dot;
    f32 hit;

    CollVec_Sub(&to_center, &bound->center, origin);
    dist_sq = Vec3_LengthSq(&to_center);
    *disc = radius * radius - dist_sq;
    if (0.0f > *disc) {
        dot = Vec3_Dot(&to_center, dir);
        *t_closest = dot;
        if (dot > 0.0f) {
            hit = dot * *t_closest + *disc;
            *disc = hit;
            return (hit > 0.0f) ? 1 : 0;
        }
        return 0;
    }
    *t_closest = g_floatMax;
    return 1;
}
