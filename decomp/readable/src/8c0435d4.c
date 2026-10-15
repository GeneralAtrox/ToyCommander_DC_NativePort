#include "game.h"

/* Fills out with the bounds of the node's collision shapes. A node without a mesh has no bounds. */
s32 MeshNode_ComputeBoundingBox(MeshNode *node, Aabb *out)
{
    const BodyShape *shapes;

    if (node->mesh == NULL) {
        return 0;
    }
    shapes = node->shapes;
    if (shapes == NULL) {
        Debug_Fatalf(g_strTabTreeSource, TABTREE_ASSERT_LINE, g_strErrNoCollision);
    }
    return Shape_GetBounds(shapes, &node->xform.pos, out);
}
