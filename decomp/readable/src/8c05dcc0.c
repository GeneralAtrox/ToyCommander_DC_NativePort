#include "game.h"

/* fsqrt FR3 (single precision, correctly rounded). */
f32 sqrtf(f32 x);

/* Moves the ray origin to the near intersection point with a sphere of squared radius disc.
 * If t_closest is the g_floatMax sentinel, the hit is cleared to zero and t_closest is returned. */
f32 Shape_RaySphereHit(Vec3 *hit, const Vec3 *origin, const Vec3 *dir, f32 t_closest, f32 disc)
{
    f32 t_hit;

    if (t_closest == g_floatMax) {
        CollVec_Splat(hit, 0.0f);
        return t_closest;
    }

    t_hit = t_closest - sqrtf(disc);
    CollVec_Scale(hit, dir, t_hit);
    CollVec_AddTo(hit, origin);
    return t_hit;
}
