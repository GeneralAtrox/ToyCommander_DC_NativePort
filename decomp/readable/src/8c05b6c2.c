#include "game.h"

/* Scratch bytes the node's mesh needs: 0x34 per entry, for the entry count stored at Mesh + 0x18. */
s32 MeshNode_GetScratchSizeA(const MeshNode *node)
{
    Mesh *mesh = node->mesh;
    u32 entry_count = *(u32 *)((u8 *)mesh + 0x18);

    return (s32)(entry_count * 0x34u);
}
