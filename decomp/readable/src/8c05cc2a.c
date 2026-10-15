#include "game.h"

/* Drops the node's reference to its mesh in the model cache. A NULL node is ignored. */
void MeshNode_ReleaseMesh(MeshNode *node)
{
    if (node == NULL) {
        return;
    }
    Model_Release(&node->mesh);
}
