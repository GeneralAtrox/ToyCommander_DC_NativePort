#include "game.h"

/* 1 if some point rel[0..count) lies on the inner side of the plane (dot with the outward normal is negative);
 * 0 if every point is outside it, or there are none. */
static s32 Occluder_AnyPointInside(const Vec3 *normal, const Vec3 *rel, u32 count)
{
    u32 i;

    for (i = 0u; i < count; i++) {
        if (Vec3_Dot(normal, &rel[i]) < 0.0f) {
            return 1;
        }
    }
    return 0;
}

/* Returns 0 when the occluder is outside the view frustum (all its corners lie beyond one side plane), else 1. */
s32 Occluder_InFrustum(const Occluder *occ)
{
    const Vec3 *camPos = &g_cameraTransform.pos;
    Vec3 rel[OCCLUDER_MAX_CORNERS];
    u32 count = (u32)occ->corner_count;
    u32 i;
    u32 plane;

    /* corners relative to the camera */
    for (i = 0u; i < count; i++) {
        rel[i].x = occ->corners[i].x - camPos->x;
        rel[i].y = occ->corners[i].y - camPos->y;
        rel[i].z = occ->corners[i].z - camPos->z;
    }

    for (plane = 0u; plane < FRUSTUM_SIDE_COUNT; plane++) {
        if (!Occluder_AnyPointInside(&g_frustumNormals[plane], rel, count)) {
            return 0;
        }
    }
    return 1;
}
