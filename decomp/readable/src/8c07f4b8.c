#include "game.h"

/* Intersects segment a-b with the plane of face `face` (through its first corner, normal normals[face]). Returns 1
 * when the hit point lies inside the face's quad. */
u32 Lib_SegmentHitsBoxFace(const f32 *a, const f32 *b, const f32 *corners, const f32 *normals, s32 face)
{
    const Vec3 *start = (const Vec3 *)a;
    const Vec3 *end = (const Vec3 *)b;
    const Vec3 *hullCorners = (const Vec3 *)corners;
    const Vec3 *faceNormal = (const Vec3 *)normals + face;
    Vec3 hit;
    Vec3 quad[LIB_QUAD_CORNERS];
    f32 denom;
    f32 absDenom;
    f32 numer;
    f32 ratio;
    s32 i;

    /* denom = dot(b - a, normal): zero when the segment is parallel to the face */
    VecAcc_Load(end);
    VecAcc_Sub(start);
    denom = VecAcc_Dot(faceNormal);
    absDenom = denom;
    if (absDenom < 0.0f) {
        absDenom = -absDenom;
    }
    if (0.0001f > absDenom) {
        return 0u;
    }

    /* hit holds b - a until it is scaled by ratio below */
    VecAcc_Store(&hit);

    for (i = 0; i < LIB_QUAD_CORNERS; i++) {
        quad[i] = hullCorners[g_hullFaceCorners[face][i]];
    }

    /* numer = dot(quad[0] - a, normal); the hit is at parameter ratio along a-b */
    VecAcc_Load(&quad[0]);
    VecAcc_Sub(start);
    numer = VecAcc_Dot(faceNormal);
    ratio = numer / denom;
    if (0.0f > ratio) {
        return 0u;
    }
    if (ratio > 1.0f) {
        return 0u;
    }

    hit.x = sh4_fmac(ratio, hit.x, start->x);
    hit.y = sh4_fmac(ratio, hit.y, start->y);
    hit.z = sh4_fmac(ratio, hit.z, start->z);

    return Lib_QuadContainsPoint(&hit.x, &quad[0].x, &faceNormal->x);
}
