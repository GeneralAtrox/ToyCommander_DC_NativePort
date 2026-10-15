#include "game.h"

/* The control word at offset 0x50 of the mesh node's data block; 0 when the node or its block is missing. */
u32 Anim_GetCtrlWord50(MeshNode *node)
{
    u8 *data;

    if (node == NULL) {
        return 0;
    }
    data = MESH_NODE_DATA_38(node);
    if (data == NULL) {
        return 0;
    }
    return *(u32 *)(data + 0x50);
}
