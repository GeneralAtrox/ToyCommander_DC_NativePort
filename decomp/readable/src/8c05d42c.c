#include "game.h"

/* Draws the node's mesh groups when its flags ask for it. Returns 1 when the groups were drawn, else 0. */
u32 MeshNode_Draw(MeshNode *node, u32 mode)
{
    u32 ret;

    if ((node->flags & MESH_NODE_CULL) == 0) {
        return 0;
    }

    /* 0x1c02 is the bit-field spec; the callee reads the flags word itself. */
    ret = Shc_BitFieldGetU32(0x1c02u, &node->flags);
    if (ret == 0 || node->mesh == NULL) {
        return 0;
    }

    ret = MeshNode_ProjectFull((MeshNode *)(uintptr_t)((s32)(uintptr_t)node));
    if (ret == 0) {
        node->flags = (node->flags & ~MESH_NODE_VIS_MASK) | MESH_NODE_VISIBLE;
    }

    sh4_set_r(14, sh4_r(14));
    (void)MeshNode_DrawGroups(node, mode << 2);
    return 1;
}
