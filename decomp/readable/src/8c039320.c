#include "game.h"

/* Writes the 8 bound corners of a mesh node: the box of a box main shape, else the cube around its bounding
 * sphere. The transform is the node's rotation, with the translation of the mesh offset when it is set. */
void MeshNode_GetBoundCorners(const MeshNode *node, Vec3 *corners)
{
    Mesh *mesh = node->mesh;
    Transform xf;
    const BodyShape *shape;

    if (mesh != NULL) {
        if ((node->flags & MESH_NODE_POS_SET) == 0u) {
            xf.pos = node->xform.pos;
        } else {
            Xmtrx_LoadTransform(&node->xform);
            Xmtrx_TranslateNeg(&mesh->offset);
            Xmtrx_StoreTranslation(&xf.pos);
        }
    }

    xf.rot = node->xform.rot;
    shape = (const BodyShape *)((const u8 *)mesh + mesh->shape_offset);
    if (shape->type == BODY_SHAPE_BOX) {
        Shape_GetBoxCorners(corners, &xf, shape);
    } else {
        Shape_GetSphereCubeCorners(corners, &xf, shape);
    }
}
