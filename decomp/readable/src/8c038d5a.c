#include "game.h"

/* Returns 1 when the box with these corners is hidden by the occluder: every corner is behind every visible face
 * and inside every silhouette plane (the planes through the camera and each silhouette edge). Returns 0 otherwise. */
s32 Occluder_HidesBox(const Occluder *occ, const Vec3 *corners)
{
    const Vec3 *cam_pos = &g_cameraTransform.pos;
    s32 corner;
    u32 face;
    s32 edge;
    u32 face_count;
    s32 edge_count;
    Vec3 d;

    for (corner = 0; corner < OCCLUDER_MAX_CORNERS; corner++) {
        face_count = (u32)occ->face_count;
        for (face = 0u; face < face_count; face++) {
            const Vec3 *face_point;

            if (occ->face_visible[face] == 0u) {
                continue;
            }
            face_point = &occ->corners[occ->faces[face][0]];
            d.x = corners[corner].x - face_point->x;
            d.y = corners[corner].y - face_point->y;
            d.z = corners[corner].z - face_point->z;
            if (Vec3_Dot(&occ->face_normals[face], &d) > 0.0f) {
                return 0;
            }
        }
    }

    for (corner = 0; corner < OCCLUDER_MAX_CORNERS; corner++) {
        edge_count = occ->edge_count;
        d.x = corners[corner].x - cam_pos->x;
        d.y = corners[corner].y - cam_pos->y;
        d.z = corners[corner].z - cam_pos->z;
        for (edge = 0; edge < edge_count; edge++) {
            if (Vec3_Dot(&occ->edge_normals[edge], &d) > 0.0f) {
                return 0;
            }
        }
    }

    return 1;
}
