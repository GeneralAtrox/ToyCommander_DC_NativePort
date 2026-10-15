#include "game.h"

/* Draws a mesh node whose vertex colours are already lit. The node is projected first; if the projection fails,
 * its flags get the failure bits and the groups are still drawn. */
u32 MeshNode_DrawPrelit(MeshNode *node, u32 mode)
{
    Mesh *mesh;
    u32 projected;

    if ((node->flags & 0x2u) == 0) {
        return 0;
    }

    /* 0x1c02: bit-field spec for the flags word */
    if (Shc_BitFieldGetU32(0x1c02u, &node->flags) == 0) {
        return 0;
    }

    mesh = node->mesh;
    if (mesh == 0) {
        return 0;
    }

    /* Bit 0 of the mesh's byte 2 selects the projection that also computes normals. */
    if ((*((u8 *)mesh + 2) & 0x1u) != 0) {
        projected = MeshNode_ProjectWithNormals(node);
    } else {
        projected = MeshNode_Project(node);
    }
    if (projected == 0) {
        node->flags = (node->flags & ~0x8u) | 0x4u;
    }

    MeshNode_DrawGroups(node, (mode << 2) | MESH_DRAW_LIT);
    return 1;
}
