#include "game.h"

/* Writes the centre of a mesh node to out. Without a mesh nothing is written. With MESH_NODE_POS_SET the
 * mesh offset is applied through the node's transform; otherwise the centre is the node's position. */
void MeshNode_GetCenter(Vec3 *out, const MeshNode *node)
{
    Mesh *mesh = node->mesh;

    if (mesh == NULL) {
        return;
    }
    if ((node->flags & MESH_NODE_POS_SET) != 0) {
        Xmtrx_LoadTransform(&node->xform);
        Xmtrx_TranslateNeg(&mesh->offset);
        Xmtrx_StoreTranslation(out);
        return;
    }
    *out = node->xform.pos;
}
