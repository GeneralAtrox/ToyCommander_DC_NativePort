#include "game.h"

/* fabs for a float: only used to compare, so the sign of zero does not matter here. */
static f32 fabs_f(f32 x)
{
    if (x < 0.0f) {
        return -x;
    }
    return x;
}

/* True when a segment parameter lies in [0, 1]. */
static int param_in_unit_range(f32 t)
{
    if (t < 0.0f) {
        return 0;
    }
    if (t > 1.0f) {
        return 0;
    }
    return 1;
}

/* Whether segment p0-p1 touches the tapered capsule from capA (radiusA) to capB (radiusB): an end inside it,
 * an end sphere, or the tapered side (a quadratic in the frame of the capsule axis). */
u32 Lib_SegmentHitsTaperedCapsule(const f32 *p0, const f32 *p1, const f32 *capA, const f32 *capB, f32 radiusA, f32 radiusB)
{
    Vec3 axis;
    Vec3 axisDir;
    Mat3 axisFrame;
    Vec3 relP0;
    Vec3 seg;
    Vec3 capBFromP0;
    Vec3 hit;
    Vec3 p0Local;
    Vec3 segLocal;
    f32 axisLenSq;
    f32 invAxisLen;
    f32 axisLen;
    f32 segAxis;
    f32 invSegAxis;
    f32 axialOffset;
    f32 tEnter;
    f32 tExit;
    f32 hitLenSq;
    f32 distSq;
    f32 radiusSlope;
    f32 radiusAtP0;
    f32 segRadiusDelta;
    f32 quadA;
    f32 quadB;
    f32 quadC;
    f32 disc;
    f32 invQuadA;
    f32 sqrtDisc;
    f32 tNear;
    f32 tFar;
    f32 axial;

    if (Lib_TaperedCylinderContainsPoint(p0, capA, capB, radiusA, radiusB)) {
        return 1;
    }
    if (Lib_TaperedCylinderContainsPoint(p1, capA, capB, radiusA, radiusB)) {
        return 1;
    }

    /* Unit axis from capA to capB, and its length. */
    Lib_Vec3SubB(&axis.x, capB, capA);
    axisLenSq = Vec3_LengthSq(&axis);
    invAxisLen = sh4_fsrra(axisLenSq);
    Lib_Vec3ScaleB(&axisDir.x, &axis.x, invAxisLen);
    axisLen = axisLenSq * invAxisLen;
    Mat3_FromForward(&axisFrame, &axisDir, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    Lib_Vec3SubB(&relP0.x, p0, capA);
    Lib_Vec3SubB(&seg.x, p1, p0);
    segAxis = Vec3_Dot(&seg, &axisDir);

    if (fabs_f(segAxis) > 1.0e-4f) {
        invSegAxis = 1.0f / segAxis;

        /* Parameter where the segment crosses capA's end plane; inside [0, 1] it may hit the end sphere. */
        tEnter = -(Vec3_Dot(&relP0, &axisDir) * invSegAxis);
        if (param_in_unit_range(tEnter)) {
            Lib_Vec3AddScaledB(&hit.x, &relP0.x, &seg.x, tEnter);
            hitLenSq = Vec3_LengthSq(&hit);
            if (radiusA * radiusA > hitLenSq) {
                return 1;
            }
        }

        /* The same for capB's end plane. */
        tExit = Vec3_Dot((const Vec3 *)Lib_Vec3SubB(&capBFromP0.x, capB, p0), &axisDir) * invSegAxis;
        if (param_in_unit_range(tExit)) {
            Lib_Vec3AddScaledB(&hit.x, p0, &seg.x, tExit);
            distSq = Vec3_DistanceSq(&hit, (const Vec3 *)capB);
            if (radiusB * radiusB > distSq) {
                return 1;
            }
        }
    }

    /* Segment in the capsule's frame (axis along z). */
    Xmtrx_LoadMat3(&axisFrame);
    Xmtrx_TransformDir(&p0Local, &relP0);
    Xmtrx_TransformDir(&segLocal, &seg);

    /* The side of the tapered capsule: radius grows linearly along the axis. */
    radiusSlope = (radiusB - radiusA) * invAxisLen;
    radiusAtP0 = sh4_fmac(radiusSlope, p0Local.z, radiusA);
    segRadiusDelta = segLocal.z * radiusSlope;

    quadA = sh4_fmac(segLocal.x, segLocal.x, segLocal.y * segLocal.y) - segRadiusDelta * segRadiusDelta;
    quadB = sh4_fmac(segLocal.x, p0Local.x, p0Local.y * segLocal.y) - radiusAtP0 * segRadiusDelta;
    quadC = sh4_fmac(p0Local.x, p0Local.x, p0Local.y * p0Local.y) - radiusAtP0 * radiusAtP0;
    disc = quadB * quadB - quadA * quadC;
    if (!(disc > 0.0f)) {
        return 0;
    }

    invQuadA = 1.0f / quadA;
    sqrtDisc = sh4_fsqrt_rm(disc);

    /* Nearer root: it counts when it lies within the segment and the axial position there is inside the axis. */
    tNear = (sqrtDisc - quadB) * invQuadA;
    if (param_in_unit_range(tNear)) {
        axialOffset = Vec3_Dot(&relP0, &axisDir);
        axial = sh4_fmac(tNear, segAxis, axialOffset);
        if (axial > 0.0f && axisLen > axial) {
            return 1;
        }
    }

    /* Farther root. */
    tFar = (-quadB - sqrtDisc) * invQuadA;
    if (!param_in_unit_range(tFar)) {
        return 0;
    }
    axialOffset = Vec3_Dot(&relP0, &axisDir);
    axial = sh4_fmac(tFar, segAxis, axialOffset);
    if (!(axial > 0.0f)) {
        return 0;
    }
    if (axisLen > axial) {
        return 1;
    }
    return 0;
}
