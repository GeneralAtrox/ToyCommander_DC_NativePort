#include "game.h"

u32 Lib_SphereOverlap(const f32 *centerA, const f32 *centerB, f32 radiusA, f32 radiusB)
{
    f32 x1, x2;

    x1 = Vec3_DistanceSq((const Vec3 *)centerB, (const Vec3 *)centerA);
    x2 = radiusA + radiusB;
    return (x1 > sh4_fmac(x2, x2, 0.0001f)) ^ 0x01u;
}
