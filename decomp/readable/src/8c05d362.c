#include "game.h"

/* Lights a mesh node's vertices in view space; nodes without a mesh are left alone. Returns 1 when lit. */
u32 MeshNode_UpdateLighting(MeshNode *node)
{
    if (node->mesh == NULL) {
        return 0;
    }
    MeshNode_ToViewSpace(node);
    MeshNode_LightVertices(node);
    return 1;
}
