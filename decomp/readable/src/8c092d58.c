#include "game.h"

static f32 AbsF(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Chord where a cylinder (axisA-axisB, radius) lying parallel to the plane (planePoint, normal) crosses the plane,
 * in the cross-section through axisA: outA and outB are its two ends. Returns 0 when the axis is not parallel to
 * the plane or the cylinder does not reach it. */
u32 Lib_CylinderPlaneChord(f32 *outA, f32 *outB, const f32 *planePoint, const f32 *normal, const f32 *axisA, const f32 *axisB, f32 radius)
{
    const Vec3 *startPoint = (const Vec3 *)axisA;
    const Vec3 *endPoint = (const Vec3 *)axisB;
    const Vec3 *planeNormal = (const Vec3 *)normal;
    Vec3 axis;
    Vec3 sideDir;
    Vec3 centreDir;
    Vec3 offset;
    f32 centreDot;
    f32 centreDist;
    f32 halfSq;
    f32 sideLenSq;
    f32 sideScale;

    axis.x = endPoint->x - startPoint->x;
    axis.y = endPoint->y - startPoint->y;
    axis.z = endPoint->z - startPoint->z;
    Vec3_Normalize(&axis, &axis);

    if (AbsF(Vec3_Dot(&axis, planeNormal)) > 0.9999f) {
        return 0;
    }

    Lib_Vec3CrossC((f32 *)&sideDir, (const f32 *)&axis, normal);
    Lib_Vec3CrossC((f32 *)&centreDir, (const f32 *)&axis, (const f32 *)&sideDir);
    Vec3_Normalize(&centreDir, &centreDir);

    centreDot = Vec3_Dot(&centreDir, planeNormal);

    Lib_Vec3SubC((f32 *)&offset, planePoint, axisA);
    centreDist = Vec3_Dot(&offset, planeNormal) / centreDot;

    halfSq = radius * radius - centreDist * centreDist;
    if (AbsF(halfSq) < 0.0001f) {
        halfSq = 0.0f;
    }
    if (halfSq < 0.0f) {
        return 0;
    }

    sideLenSq = Vec3_LengthSq(&sideDir);
    sideScale = sh4_fsqrt_rm(halfSq / sideLenSq);
    Lib_Vec3ScaleC((f32 *)&sideDir, (const f32 *)&sideDir, sideScale);

    Lib_Vec3AddScaledC((f32 *)&centreDir, axisA, (const f32 *)&centreDir, centreDist);

    Lib_Vec3AddC(outA, (const f32 *)&centreDir, (const f32 *)&sideDir);
    Lib_Vec3SubC(outB, (const f32 *)&centreDir, (const f32 *)&sideDir);

    return 1;
}
