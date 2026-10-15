#include "game.h"

/* Measures one chord end along depthNormal from the plane's depth. A depth below *minDepth replaces it, and
 * the end becomes the point. */
static void keepDeeperEnd(const Vec3 *end, f32 planeDepth, const f32 *depthNormal, f32 *point, f32 *minDepth)
{
    f32 depth;

    depth = Vec3_Dot(end, (const Vec3 *)depthNormal) - planeDepth;
    if (*minDepth > depth) {
        *minDepth = depth;
        *(Vec3 *)point = *end;
    }
}

/* The cylinder's chord on the plane (planePoint, planeNormal), clipped by the three side planes. Each remaining
 * end that is deeper than *minDepth along depthNormal replaces it, with its point. */
void Lib_CylinderFaceDepth(f32 *point, f32 *minDepth, const f32 *depthNormal, const f32 *planePoint, const f32 *planeNormal, const f32 *clipPoint0, const f32 *clipNormal0, const f32 *clipPoint1, const f32 *clipNormal1, const f32 *clipPoint2, const f32 *clipNormal2, const f32 *axisA, const f32 *axisB, f32 radius)
{
    Vec3 chordA;
    Vec3 chordB;
    f32 planeDepth;

    if (Lib_CylinderPlaneChord((f32 *)&chordA, (f32 *)&chordB, planePoint, planeNormal, axisA, axisB, radius) == 0u) {
        return;
    }
    if (Lib_ClipSegmentToPlane((f32 *)&chordA, (f32 *)&chordB, clipPoint0, clipNormal0) != 0u) {
        return;
    }
    if (Lib_ClipSegmentToPlane((f32 *)&chordA, (f32 *)&chordB, clipPoint1, clipNormal1) != 0u) {
        return;
    }
    if (Lib_ClipSegmentToPlane((f32 *)&chordA, (f32 *)&chordB, clipPoint2, clipNormal2) != 0u) {
        return;
    }

    planeDepth = Vec3_Dot((const Vec3 *)planePoint, (const Vec3 *)depthNormal);
    keepDeeperEnd(&chordA, planeDepth, depthNormal, point, minDepth);
    keepDeeperEnd(&chordB, planeDepth, depthNormal, point, minDepth);
}
