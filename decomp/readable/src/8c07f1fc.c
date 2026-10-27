#include "game.h"

/* Tests whether point lies inside the tapered cylinder from a (radius radiusA) to b (radius radiusB). */
u32 Lib_TaperedCylinderContainsPoint(const f32 *point, const f32 *a, const f32 *b, f32 radiusA, f32 radiusB)
{
    Vec3 offset;
    f32 axisLengthSq;
    f32 projection;
    f32 radiusDelta;
    f32 scaledRadius;
    f32 crossLengthSq;

    VecAcc_Load((const Vec3 *)b);
    VecAcc_Sub((const Vec3 *)a);
    axisLengthSq = VecAcc_LengthSq();

    offset.x = point[0] - a[0];
    offset.y = point[1] - a[1];
    offset.z = point[2] - a[2];

    /* Position of the point along the axis, in units of the axis length. */
    projection = VecAcc_Dot(&offset);
    if (projection < 0.0f || projection > axisLengthSq) {
        return 0u;
    }

    /* Cone radius at that position, scaled by the axis length squared. */
    radiusDelta = radiusB - radiusA;
    scaledRadius = sh4_fmac(projection, radiusDelta, radiusA * axisLengthSq);

    /* Distance from the axis, compared with the cone radius at that position. */
    VecAcc_Cross(&offset);
    crossLengthSq = VecAcc_LengthSq();
    if (crossLengthSq * axisLengthSq > scaledRadius * scaledRadius) {
        return 0u;
    }
    return 1u;
}
