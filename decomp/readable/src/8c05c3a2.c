#include "game.h"

/* Draws a mesh node's shapes. Shapes already placed on the node are drawn as they are; otherwise the mesh's main
 * shape is copied with the node's transform (its centre offset applied) and that copy is drawn. */
void MeshNode_DrawShape(MeshNode *node, u32 color)
{
    Mesh *mesh;
    Transform shape_xf;
    Mat3 scaled_rot;
    u8 shape_copy[BODY_SHAPE_SIZE_3];
    u8 *dst;
    const u8 *src;
    f32 axis_len_sq;
    f32 inv_axis_len;
    f32 size_scale;

    mesh = node->mesh;
    if (mesh == NULL) {
        return;
    }

    if (node->shapes != NULL) {
        (void)Shape_Draw(node, node->shapes, color);
        return;
    }

    shape_xf.rot = node->xform.rot;
    if ((node->flags & MESH_NODE_POS_SET) != 0) {
        Mat3_MulVec3(&shape_xf.pos, &node->xform.rot, &mesh->offset);
        shape_xf.pos.x = -shape_xf.pos.x;
        shape_xf.pos.y = -shape_xf.pos.y;
        shape_xf.pos.z = -shape_xf.pos.z;
    } else {
        shape_xf.pos.x = 0.0f;
        shape_xf.pos.y = 0.0f;
        shape_xf.pos.z = 0.0f;
    }

    axis_len_sq = Vec3_LengthSq(&shape_xf.rot.row[0]);
    inv_axis_len = sh4_fsrra(axis_len_sq);
    Mat3_Scale(&scaled_rot, &shape_xf.rot, inv_axis_len);
    size_scale = 1.0f / inv_axis_len;

    dst = shape_copy;
    src = (const u8 *)mesh + mesh->shape_offset;
    Shape_CopyTransformed(&dst, &src, &shape_xf, &scaled_rot, size_scale);
    (void)Shape_Draw(node, (const BodyShape *)shape_copy, color);
}
