#include "game.h"

/* Ray against a convex hull: the distance along dir to the nearest face the ray enters, with the hit point written
 * to *hit. Returns g_floatMax and a zero point when the origin is inside the hull. */
f32 Shape_RayHitHull(Vec3 *hit, const Vec3 *origin, const Vec3 *dir, const HullBody *hull)
{
    Vec3 quad[HULL_FACE_CORNERS];
    Vec3 offset;
    Vec3 point;
    f32 nearest;
    s32 inside_count;
    s32 face;
    s32 corner;

    CollVec_Splat(hit, g_floatMax);
    nearest = g_floatMax;
    inside_count = 0;

    for (face = 0; face < HULL_FACES; face++) {
        const Vec3 *normal = &hull->normals[face];
        f32 inside_dot;
        f32 approach;
        f32 distance;

        for (corner = 0; corner < HULL_FACE_CORNERS; corner++) {
            quad[corner] = hull->corners[g_hullFaceCorners[face][corner]];
        }

        CollVec_Sub(&offset, &quad[0], origin);
        inside_dot = Vec3_Dot(normal, &offset);
        if (!(0.0f > inside_dot)) {
            inside_count++;
            continue;
        }

        approach = Vec3_Dot(normal, dir);
        if (!(-0.0001f > approach)) {
            continue;
        }

        distance = inside_dot / approach;
        if (0.0f > distance) {
            continue;
        }
        if (!(nearest > distance)) {
            continue;
        }

        CollVec_Scale(&point, dir, distance);
        CollVec_AddTo(&point, origin);
        if (!Lib_QuadContainsPoint((const f32 *)&point, (const f32 *)quad, (const f32 *)normal)) {
            continue;
        }

        *hit = point;
        nearest = distance;
    }

    if (inside_count == HULL_FACES) {
        CollVec_Splat(hit, 0.0f);
    }
    return nearest;
}
