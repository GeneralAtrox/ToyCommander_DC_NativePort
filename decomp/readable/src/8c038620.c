#include "game.h"

/* The count slot of the undirected edge a-b: an edge is counted at [min][max]. */
static u32 *Occluder_EdgeCountSlot(u32 counts[OCCLUDER_MAX_CORNERS][OCCLUDER_MAX_CORNERS], s32 a, s32 b)
{
    if (a < b) {
        return &counts[a][b];
    }
    return &counts[b][a];
}

/* The corner after corner on the silhouette loop. A chain that is not closed ends in a corner with no next, so the
 * walk can step to -1 and beyond: the original reads index -1 as the word just below next_corner (the z of the
 * corner it copied last, which for -1 is the corner count), and 8..15 as the edge counts that follow it. */
static s32 Occluder_NextCorner(const s32 next_corner[OCCLUDER_MAX_CORNERS],
                               u32 counts[OCCLUDER_MAX_CORNERS][OCCLUDER_MAX_CORNERS],
                               const Occluder *occ, s32 corner)
{
    s32 count_index;

    if (corner == -1) {
        return occ->corner_count;
    }
    if (corner >= OCCLUDER_MAX_CORNERS && corner < 2 * OCCLUDER_MAX_CORNERS) {
        count_index = corner - OCCLUDER_MAX_CORNERS;
        return (s32)counts[count_index / OCCLUDER_MAX_CORNERS][count_index % OCCLUDER_MAX_CORNERS];
    }
    return next_corner[corner];
}

/* Finds the silhouette of an occluder seen from the camera. An edge of a visible face that no other visible face
 * shares is on the silhouette. These edges form a loop in winding order; each one gets the unit normal of the
 * plane through the camera and the edge. */
void Occluder_BuildSilhouette(Occluder *occ)
{
    u32 edge_counts[OCCLUDER_MAX_CORNERS][OCCLUDER_MAX_CORNERS];
    s32 next_corner[OCCLUDER_MAX_CORNERS];
    const Vec3 *eye = &g_cameraTransform.pos;
    s32 face;
    s32 side;
    s32 edge_total = 0;
    s32 edge;
    s32 corner;

    Mem_Zero(edge_counts, sizeof(edge_counts));
    /* Clear the local copy as well, so the counts start at zero whatever Mem_Zero did to it. */
    for (face = 0; face < OCCLUDER_MAX_CORNERS; face++) {
        for (side = 0; side < OCCLUDER_MAX_CORNERS; side++) {
            edge_counts[face][side] = 0u;
        }
    }
    /* Only the occluder's own corners start unlinked. */
    for (corner = 0; corner < OCCLUDER_MAX_CORNERS; corner++) {
        next_corner[corner] = (corner < occ->corner_count) ? -1 : 0;
    }

    for (face = 0; face < occ->face_count; face++) {
        if (occ->face_visible[face] == 0u) {
            continue;
        }
        for (side = 0; side < 4; side++) {
            s32 a = occ->faces[face][side];
            s32 b = occ->faces[face][(side + 1) & 3];
            u32 *count = Occluder_EdgeCountSlot(edge_counts, a, b);

            *count += 1u;
        }
    }

    for (face = 0; face < occ->face_count; face++) {
        if (occ->face_visible[face] == 0u) {
            continue;
        }
        for (side = 0; side < 4; side++) {
            s32 a = occ->faces[face][side];
            s32 b = occ->faces[face][(side + 1) & 3];

            if (*Occluder_EdgeCountSlot(edge_counts, a, b) == 1u) {
                next_corner[a] = b;
                edge_total += 1;
            }
        }
    }

    occ->edge_count = edge_total;
    if (edge_total == 0) {
        return;
    }

    corner = 0;
    while (next_corner[corner] == -1) {
        corner++;
    }

    for (edge = 0; edge < edge_total; edge++) {
        s32 following = Occluder_NextCorner(next_corner, edge_counts, occ, corner);
        Vec3 cam_to_a;
        Vec3 cam_to_b;
        Vec3 normal;

        cam_to_a.x = occ->corners[corner].x - eye->x;
        cam_to_a.y = occ->corners[corner].y - eye->y;
        cam_to_a.z = occ->corners[corner].z - eye->z;
        cam_to_b.x = occ->corners[following].x - eye->x;
        cam_to_b.y = occ->corners[following].y - eye->y;
        cam_to_b.z = occ->corners[following].z - eye->z;

        normal.x = cam_to_a.y * cam_to_b.z - cam_to_a.z * cam_to_b.y;
        normal.y = cam_to_a.z * cam_to_b.x - cam_to_a.x * cam_to_b.z;
        normal.z = cam_to_a.x * cam_to_b.y - cam_to_a.y * cam_to_b.x;

        Vec3_Normalize(&occ->edge_normals[edge], &normal);
        corner = following;
    }
}
