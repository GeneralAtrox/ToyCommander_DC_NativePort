#include "game.h"

/* Draws every polygon group of a mesh node. Lit nodes use their own vertex colours (node->scratch); the other
 * modes take the lighting path first. The material's COLOR2 flag is cleared for the groups when asked, and
 * restored afterwards. Returns 0 when the mesh has no polygons, else 1. */
s32 MeshNode_DrawGroups(MeshNode *node, u32 mode)
{
    MeshIter it = { 0 };
    MeshPolyFn out_fn = 0;
    u32 group_mode;
    s32 has_next;

    if ((mode & MESH_DRAW_LIT) == 0) {
        Lights_ToViewSpace(node);
    } else {
        g_meshScratchBase = node->scratch;
    }

    /* Bit 1 of the emit set index comes from the runtime bitfield. */
    group_mode = mode | (Shc_BitFieldGetU32(0x1c02u, &node->flags) & 0x2u);

    MeshIter_Init(&it, node->mesh);
    if (it.polys_left == 0) {
        return 0;
    }

    for (;;) {
        Material *material;
        u32 saved_flags;

        Mesh_SetupGroupHeader(&out_fn, it.group, group_mode);

        material = g_curMaterial;
        saved_flags = material->flags;
        if ((group_mode & MESH_DRAW_CLEAR_COLOR2) != 0) {
            material->flags &= ~MATERIAL_COLOR2;
        }

        has_next = MeshIter_NextGroup(&it, out_fn);
        g_curMaterial->flags = saved_flags;

        if (has_next == 0) {
            break;
        }
    }

    return 1;
}
