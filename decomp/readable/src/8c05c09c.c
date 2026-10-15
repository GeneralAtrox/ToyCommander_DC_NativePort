#include "game.h"

/* Draws a sphere BodyShape at the node's position, in view space: the poles and 7 latitude rings of 16 points,
 * joined by spokes. Returns the record after the sphere. */
const BodyShape *Shape_DrawSphere(MeshNode *node, const BodyShape *shape, u32 color)
{
    Mat3 view_mat;
    Vec3 circle[16];      /* the 16 points of the unit circle, in view space */
    Vec3 rings[2][16];    /* ring k is in rings[k & 1]; ring 0 is the pole */
    Vec3 offset;          /* world centre, then the centre of each ring */
    Vec3 center;          /* sphere centre in view space */
    Vec3 axis;            /* the node's z axis in view space */
    f32 radius;
    f32 sin_t;
    f32 cos_t;
    f32 sin_r;
    f32 cos_r;
    u32 k;

    radius = shape->radius;
    offset.x = node->xform.pos.x + shape->center.x;
    offset.y = node->xform.pos.y + shape->center.y;
    offset.z = node->xform.pos.z + shape->center.z;

    Xmtrx_LoadTransform(&g_viewTransform);
    Xmtrx_TransformPoint(&center, &offset);
    Xmtrx_MulMat3(&node->xform.rot);
    Xmtrx_StoreMat3(&view_mat);
    Mat3_RingPoints16(&view_mat, circle);

    axis.x = view_mat.row[0].z;
    axis.y = view_mat.row[1].z;
    axis.z = view_mat.row[2].z;

    offset.x = center.x + axis.x * radius;
    offset.y = center.y + axis.y * radius;
    offset.z = center.z + axis.z * radius;
    Vec3_ScaleAddArray16(rings[0], &offset, circle, 0.0f);

    /* Each step is 0x1000 of the FPU's angle units, 1/16 of a turn (22.5 degrees). */
    for (k = 1u; k < 9u; k++) {
        sh4_fsca(k * 0x1000u, &sin_t, &cos_t);
        cos_r = cos_t * radius;
        sin_r = sin_t * radius;

        offset.x = center.x + axis.x * cos_r;
        offset.y = center.y + axis.y * cos_r;
        offset.z = center.z + axis.z * cos_r;
        Vec3_ScaleAddArray16(rings[k & 1u], &offset, circle, sin_r);

        Draw_Spokes16(rings[(k - 1u) & 1u], rings[k & 1u], color);
        Draw_Ring16(rings[k & 1u], color);
    }

    return (const BodyShape *)((const u8 *)shape + BODY_SHAPE_SIZE_SPHERE);
}
