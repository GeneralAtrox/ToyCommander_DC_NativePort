#include "game.h"

/* Draws a mesh node. A node with its own shape list draws that list. Otherwise the mesh's main shape is copied
 * with the node's transform (the mesh offset is rotated and negated into the position), and the copy is drawn. */
void MeshNode_DrawShape(MeshNode *node, u32 color)
{
    Mesh *mesh;
    const BodyShape *shapes;
    Transform xf;
    Mat3 scaled_rot;
    u8 shape_copy[BODY_SHAPE_SIZE_3];
    u8 *dst;
    const u8 *src;
    f32 scale;
    f32 inv_scale;

    mesh = node->mesh;
    if (mesh == NULL) {
        return;
    }

    shapes = node->shapes;
    if (shapes != NULL) {
        Shape_Draw(node, shapes, color);
        return;
    }

    xf.rot = node->xform.rot;
    if ((node->flags & MESH_NODE_POS_SET) != 0) {
        Mat3_MulVec3(&xf.pos, &node->xform.rot, (Vec3 *)((u8 *)mesh + 0x0c));
        xf.pos.x = -xf.pos.x;
        xf.pos.y = -xf.pos.y;
        xf.pos.z = -xf.pos.z;
    } else {
        xf.pos.x = 0.0f;
        xf.pos.y = 0.0f;
        xf.pos.z = 0.0f;
    }

    scale = sh4_fsrra(Vec3_LengthSq(&xf.rot.row[0]));
    Mat3_Scale(&scaled_rot, &xf.rot, scale);
    inv_scale = 1.0f / scale;

    dst = shape_copy;
    src = (const u8 *)mesh + mesh->shape_offset;
    Shape_CopyTransformed(&dst, &src, &xf, &scaled_rot, inv_scale);

    Shape_Draw(node, (const BodyShape *)shape_copy, color);
}
