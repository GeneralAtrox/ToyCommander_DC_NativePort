#include "game.h"

s32 Shape_RayNearBound(const Vec3 *origin, const Vec3 *dir, const ShapeBound *bound, f32 *t_closest, f32 *disc)
{
    u32 n1;
    Vec3 vec3;
    f32 x1, x2, x3, x4;

    x1 = bound->radius;
    CollVec_Sub(&vec3, (const Vec3 *)bound, origin);
    *disc = x1 * x1 - Vec3_LengthSq(&vec3);
    if (!(0.0f > *disc)) {
        *t_closest = g_floatMax;
        n1 = 1;
    } else {
        x2 = Vec3_Dot(&vec3, dir);
        *t_closest = x2;
        if (!(x2 > 0.0f)) {
            n1 = 0;
        } else {
            x3 = *t_closest;
            x4 = sh4_fmac(x3, x3, *disc);
            *disc = x4;
            n1 = x4 > 0.0f;
        }
    }
    return (s32)n1;
}
