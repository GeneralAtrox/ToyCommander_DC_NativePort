#include "game.h"

/* The function's stack frame, in the original's order. A broken edge chain makes the original index
 * the link table out of range into its neighbours (mid before it, counts after it), so the locals are
 * kept together and links are read through the frame's words. */
typedef struct SilhouetteFrame {
    u32 edge;                                       /* 0x00 */
    Vec3 debug;                                     /* 0x04: never read (left-over debug) */
    Vec3 b_rel;                                     /* 0x10: edge end - camera */
    Vec3 a_rel;                                     /* 0x1c: edge start - camera */
    Vec3 normal;                                    /* 0x28: a_rel x b_rel */
    Vec3 mid;                                       /* 0x34: edge midpoint, never read */
    s32 next[OCCLUDER_MAX_CORNERS];                 /* 0x40: end corner of the edge starting at a corner */
    s32 counts[OCCLUDER_MAX_CORNERS][OCCLUDER_MAX_CORNERS]; /* 0x60: visible faces using edge [lo][hi] */
} SilhouetteFrame;

/* next[corner], read like the original (no bounds). */
static s32 link_of(SilhouetteFrame *frame, s32 corner)
{
    s32 *words = (s32 *)frame;
    s32 next_word = (s32)(((u8 *)frame->next - (u8 *)frame) / 4);
    return words[next_word + corner];
}

/* Counts the edge (a, b) of a visible face, indexed by the lower corner first. */
static void count_edge(SilhouetteFrame *frame, s32 a, s32 b)
{
    if (a > b) {
        frame->counts[b][a]++;
    } else {
        frame->counts[a][b]++;
    }
}

/* Number of visible faces using the edge (a, b). */
static s32 edge_uses(SilhouetteFrame *frame, s32 a, s32 b)
{
    if (a > b) {
        return frame->counts[b][a];
    }
    return frame->counts[a][b];
}

/* Finds the silhouette edges of the occluder (edges used by exactly one visible face), chains them
 * corner to corner, and stores the unit normal of the plane through the camera and each edge. */
void Occluder_BuildSilhouette(Occluder *occ)
{
    SilhouetteFrame frame;
    u32 edge_count;
    u32 face;
    u32 i;
    s32 cur;
    s32 k;

    Mem_Zero(frame.counts, sizeof(frame.counts));

    for (face = 0; face < (u32)occ->face_count; face++) {
        if (occ->face_visible[face] == 0) {
            continue;
        }
        for (k = 0; k < 4; k++) {
            count_edge(&frame, occ->faces[face][k], occ->faces[face][(k + 1) & 3]);
        }
    }

    for (i = 0; i < (u32)occ->corner_count; i++) {
        frame.next[i] = -1;
    }

    /* Link each silhouette edge's start corner to its end corner. */
    edge_count = 0;
    for (face = 0; face < (u32)occ->face_count; face++) {
        if (occ->face_visible[face] == 0) {
            continue;
        }
        for (k = 0; k < 4; k++) {
            s32 a = occ->faces[face][k];
            s32 b = occ->faces[face][(k + 1) & 3];
            if (edge_uses(&frame, a, b) == 1) {
                edge_count++;
                frame.next[a] = b;
            }
        }
    }

    occ->edge_count = (s32)edge_count;
    if (edge_count == 0) {
        return;
    }

    cur = 0;
    while (link_of(&frame, cur) == -1) {
        cur++;
    }

    for (frame.edge = 0; frame.edge < edge_count; frame.edge++) {
        const Vec3 *cam = &g_cameraTransform.pos;
        const Vec3 *end;
        Vec3 *normal_out;

        frame.mid = occ->corners[cur];
        frame.a_rel.x = occ->corners[cur].x - cam->x;
        frame.a_rel.y = occ->corners[cur].y - cam->y;
        frame.a_rel.z = occ->corners[cur].z - cam->z;

        cur = link_of(&frame, cur);
        end = &occ->corners[cur];
        frame.b_rel.x = end->x - cam->x;
        frame.b_rel.y = end->y - cam->y;
        frame.b_rel.z = end->z - cam->z;

        frame.mid.x = frame.mid.x + end->x;
        frame.mid.y = frame.mid.y + end->y;
        frame.mid.z = frame.mid.z + end->z;
        frame.mid.x = frame.mid.x * 0.5f;
        frame.mid.y = frame.mid.y * 0.5f;
        frame.mid.z = frame.mid.z * 0.5f;

        frame.normal.x = frame.a_rel.y * frame.b_rel.z - frame.a_rel.z * frame.b_rel.y;
        frame.normal.y = frame.a_rel.z * frame.b_rel.x - frame.a_rel.x * frame.b_rel.z;
        frame.normal.z = frame.a_rel.x * frame.b_rel.y - frame.a_rel.y * frame.b_rel.x;
        normal_out = &occ->edge_normals[frame.edge];
        Vec3_Normalize(normal_out, &frame.normal);

        frame.debug.x = normal_out->x * 250.0f;
        frame.debug.y = normal_out->y * 250.0f;
        frame.debug.z = normal_out->z * 250.0f;
        frame.debug.x = frame.debug.x + frame.mid.x;
        frame.debug.y = frame.debug.y + frame.mid.y;
        frame.debug.z = frame.debug.z + frame.mid.z;
    }
}
