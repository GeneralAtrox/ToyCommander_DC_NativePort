#include "game.h"

/* Vec3 routines called with the f32 arrays this file uses. */
static f32 vecDot3(const f32 *a, const f32 *b)
{
    return Vec3_Dot((const Vec3 *)a, (const Vec3 *)b);
}

static f32 vecLengthSq3(const f32 *v)
{
    return Vec3_LengthSq((const Vec3 *)v);
}

static void vecNormalize3(f32 *out, const f32 *v)
{
    Vec3_Normalize((Vec3 *)out, (const Vec3 *)v);
}

static void vecCopy3(f32 *dst, const f32 *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

/* 1 when p lies beyond one of the four neighbouring face planes by more than the tolerance. */
static s32 pointBeyondFace(const f32 *p, const f32 *neighbor[4], const f32 faceDot[4])
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (vecDot3(p, neighbor[i]) - faceDot[i] > 0.0001f) {
            return 1;
        }
    }
    return 0;
}

/* 1 when segment a-b is clipped away by one of the four face planes. */
static s32 segmentClippedAway(f32 *a, f32 *b, const f32 *corner[4], const f32 *neighbor[4])
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (Lib_ClipSegmentToPlane(a, b, corner[i], neighbor[i]) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Gap of p past the face plane; it replaces the deepest contact so far when it is larger. */
static void keepDeeperPoint(f32 *depth, f32 *point, const f32 *p, const f32 *normal, f32 planeOffset)
{
    f32 gap = vecDot3(p, normal) - planeOffset;

    if (*depth > gap) {
        *depth = gap;
        vecCopy3(point, p);
    }
}

/* Deepest contact of the tapered capsule with face `face` of the box. A contact at depth <= 0 that is
 * deeper than out->depth replaces it. */
void Lib_TaperedCapsuleBoxFaceContact(LibContact *out, const f32 *corners, const f32 *normals, s32 face, const f32 *capA, const f32 *capB, f32 radiusA, f32 radiusB)
{
    const f32 *normal = normals + 3 * face;
    const f32 *corner[4];
    const f32 *opposite[4];
    const f32 *neighbor[4];
    f32 faceDot[4];
    f32 depth = g_floatMax;
    f32 point[3] = { 0.0f, 0.0f, 0.0f };
    f32 axis[3];
    f32 cross[3];
    f32 side[3];
    f32 dir[3];
    f32 endA[3];
    f32 endB[3];
    f32 capAPlus[3];
    f32 capAMinus[3];
    f32 capBPlus[3];
    f32 capBMinus[3];
    f32 *diff;
    f32 *sideDir;
    f32 planeOffset;
    f32 dotA;
    f32 dotB;
    s32 i;

    for (i = 0; i < 4; i++) {
        corner[i] = corners + 3 * g_hullFaceCorners[face][i];
        opposite[i] = corners + 3 * g_hullFaceOppositeCorners[face][i];
        neighbor[i] = normals + 3 * g_hullFaceNeighbors[face][i];
    }

    /* The capsule's ends, pushed out by their radii across the axis within the face plane. */
    Lib_Vec3SubC(axis, capB, capA);
    vecNormalize3(axis, axis);
    Lib_Vec3CrossC(cross, axis, normal);
    if (vecLengthSq3(cross) > 9.999999e-09f) {
        Lib_Vec3CrossC(side, axis, cross);
        vecNormalize3(side, side);
        Lib_Vec3ScaleC(endA, side, radiusA);
        Lib_Vec3ScaleC(endB, side, radiusB);
        if (0.0f > vecDot3(side, normal)) {
            Lib_Vec3AddToC(endA, capA);
            Lib_Vec3AddToC(endB, capB);
        } else {
            Lib_Vec3SubC(endA, capA, endA);
            Lib_Vec3SubC(endB, capB, endB);
        }
    } else {
        vecCopy3(endA, capA);
        vecCopy3(endB, capB);
    }

    /* endA is the end that lies lower along the normal. */
    dotA = vecDot3(endA, normal);
    dotB = vecDot3(endB, normal);
    if (dotA > dotB) {
        vecCopy3(endA, endB);
    }

    for (i = 0; i < 4; i++) {
        faceDot[i] = vecDot3(corner[i], neighbor[i]);
    }

    if (pointBeyondFace(endA, neighbor, faceDot)) {
        /* The end is off the face's quad: the cylinder tests against each side plane and cap. */
        Lib_CylinderFaceDepth(point, &depth, normal, corner[0], neighbor[0], corner[1], neighbor[1], corner[2], neighbor[2], corner[3], neighbor[3], capA, capB, radiusA);
        Lib_CylinderFaceDepth(point, &depth, normal, corner[1], neighbor[1], corner[2], neighbor[2], corner[3], neighbor[3], corner[0], neighbor[0], capA, capB, radiusA);
        Lib_CylinderFaceDepth(point, &depth, normal, corner[2], neighbor[2], corner[3], neighbor[3], corner[0], neighbor[0], corner[1], neighbor[1], capA, capB, radiusA);
        Lib_CylinderFaceDepth(point, &depth, normal, corner[3], neighbor[3], corner[0], neighbor[0], corner[1], neighbor[1], corner[2], neighbor[2], capA, capB, radiusA);
        Lib_CylinderFaceDepth(point, &depth, normal, corner[0], neighbor[0], corner[1], neighbor[1], corner[2], neighbor[2], corner[3], neighbor[3], capB, capA, radiusB);
        Lib_CylinderFaceDepth(point, &depth, normal, corner[1], neighbor[1], corner[2], neighbor[2], corner[3], neighbor[3], corner[0], neighbor[0], capB, capA, radiusB);
        Lib_CylinderFaceDepth(point, &depth, normal, corner[2], neighbor[2], corner[3], neighbor[3], corner[0], neighbor[0], corner[1], neighbor[1], capB, capA, radiusB);
        Lib_CylinderFaceDepth(point, &depth, normal, corner[3], neighbor[3], corner[0], neighbor[0], corner[1], neighbor[1], corner[2], neighbor[2], capB, capA, radiusB);
    } else {
        vecCopy3(point, endA);
        diff = Lib_Vec3SubC(side, endA, corner[0]);
        depth = vecDot3(diff, normal);
    }

    /* The contact needs the box's side edges when the end is above the face or off its quad. */
    if (depth > 0.0001f || pointBeyondFace(point, neighbor, faceDot)) {
        planeOffset = vecDot3(corner[0], normal);
        for (i = 0; i < 4; i++) {
            Lib_EdgeTaperedCapsuleDepth(point, &depth, corner[0], normal, corner[i], opposite[i], capA, capB, radiusA, radiusB);
        }

        /* The capsule's two side lines, lying at the radii in the face plane. */
        sideDir = Lib_Vec3CrossC(side, cross, axis);
        vecNormalize3(dir, sideDir);
        Lib_Vec3ScaleC(side, dir, radiusA);
        Lib_Vec3AddC(capAPlus, capA, side);
        Lib_Vec3SubC(capAMinus, capA, side);
        Lib_Vec3ScaleC(side, dir, radiusB);
        Lib_Vec3AddC(capBPlus, capB, side);
        Lib_Vec3SubC(capBMinus, capB, side);

        if (!segmentClippedAway(capAPlus, capBPlus, corner, neighbor)) {
            keepDeeperPoint(&depth, point, capAPlus, normal, planeOffset);
            keepDeeperPoint(&depth, point, capBPlus, normal, planeOffset);
        }
        if (!segmentClippedAway(capBMinus, capAMinus, corner, neighbor)) {
            keepDeeperPoint(&depth, point, capBMinus, normal, planeOffset);
            keepDeeperPoint(&depth, point, capAMinus, normal, planeOffset);
        }
    }

    /* Depths in [0, 1) count as touching. */
    if (!(depth < 0.0f) && depth < 1.0f) {
        depth = 0.0f;
    }

    if (!(depth > 0.0f) && depth > out->depth) {
        vecCopy3(out->point, point);
        vecCopy3(out->normal, normal);
        out->depth = depth;
    }
}
