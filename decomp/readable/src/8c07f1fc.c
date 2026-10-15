#include "game.h"

/* Tests whether point lies inside the tapered cylinder from a (radius radiusA) to b (radius radiusB). */
u32 Lib_TaperedCylinderContainsPoint(const f32 *point, const f32 *a, const f32 *b, f32 radiusA, f32 radiusB)
{
    /* The original keeps its inputs and intermediate results in this frame on the stack. */
    struct {
        f32 axisLengthSq;   /* 0x00: |b - a|^2 */
        f32 radiusA;        /* 0x04 */
        f32 scaledRadius;   /* 0x08: radius at the projection, times |b - a|^2 */
        u32 aAddr;          /* 0x0c */
        f32 radiusB;        /* 0x10 */
        u32 pointAddr;      /* 0x14 */
        u32 bAddr;          /* 0x18 */
        Vec3 offset;        /* 0x1c: point - a */
    } frame;
    f32 projection;
    f32 radiusDelta;
    f32 crossLengthSq;

    frame.pointAddr = (u32)(uintptr_t)point;
    frame.aAddr = (u32)(uintptr_t)a;
    frame.bAddr = (u32)(uintptr_t)b;
    frame.radiusA = radiusA;
    frame.radiusB = radiusB;

    VecAcc_Load((const Vec3 *)b);
    VecAcc_Sub((const Vec3 *)a);
    frame.axisLengthSq = VecAcc_LengthSq();

    frame.offset.x = point[0] - a[0];
    frame.offset.y = point[1] - a[1];
    frame.offset.z = point[2] - a[2];

    /* Position of the point along the axis, in units of the axis length. */
    projection = VecAcc_Dot(&frame.offset);
    if (projection < 0.0f) {
        return 0u;
    }
    if (projection > frame.axisLengthSq) {
        return 0u;
    }

    radiusDelta = frame.radiusB - frame.radiusA;
    frame.scaledRadius = projection * radiusDelta + frame.radiusA * frame.axisLengthSq;

    /* Distance from the axis, compared with the cone radius at that position. */
    VecAcc_Cross(&frame.offset);
    crossLengthSq = VecAcc_LengthSq();
    if (crossLengthSq * frame.axisLengthSq > frame.scaledRadius * frame.scaledRadius) {
        return 0u;
    }
    return 1u;
}
