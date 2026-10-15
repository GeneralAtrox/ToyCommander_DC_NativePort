#include "game.h"

/* Clears hit to g_floatMax, then tests the ray against the sphere's bound. A ray that misses the bound
 * returns g_floatMax; otherwise the result is that of Shape_RaySphereHit. */
f32 Shape_RayHitSphere(Vec3 *hit, const Vec3 *origin, const Vec3 *dir, const ShapeBound *sphere)
{
    f32 t_closest = 0.0f;
    f32 disc = 0.0f;
    s32 bound_hit;

    CollVec_Splat(hit, g_floatMax);
    bound_hit = Shape_RayNearBound(origin, dir, sphere, &t_closest, &disc);
    if (bound_hit == 0) {
        return g_floatMax;
    }
    return Shape_RaySphereHit(hit, origin, dir, t_closest, disc);
}
