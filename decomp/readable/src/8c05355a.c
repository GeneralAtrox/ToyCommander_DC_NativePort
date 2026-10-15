#include "game.h"

/* Picks the polygon emit function for a group and fills in the group's PVR polygon header (g_meshHeaders),
 * then sends the header to the display list. A group with a texture uses the textured headers. */
void Mesh_SetupGroupHeader(MeshPolyFn *out_fn, const MeshGroup *group, u32 mode)
{
    u32 draw_set = mode & MESH_DRAW_EMIT_SET_MASK;
    u32 no_shadow = mode & MESH_DRAW_NO_SHADOW;
    const MeshEmitSet *emit_set;
    SpriteTexture *texture;
    PvrPolyHeader *header;
    u32 material_flags;
    u32 flags_low;
    u32 field;
    u32 bits;
    s32 list;

    texture = Mesh_BeginGroup(group);
    material_flags = g_curMaterial->flags;
    emit_set = &g_meshEmitSets[draw_set];

    if (texture == NULL) {
        if (g_pvrListType == PVR_LIST_OPAQUE) {
            header = &g_meshHeaders[MESH_HEADER_FLAT_OPAQUE];
        } else {
            header = &g_meshHeaders[MESH_HEADER_FLAT_TRANSLUCENT];
        }
        *out_fn = emit_set->untextured;
    } else {
        if (g_pvrListType == PVR_LIST_OPAQUE && (g_meshGroupFlags & MESH_GROUP_KEEP_LIST) == 0u) {
            g_pvrListType = (s32)texture->has_alpha;
        }

        list = g_pvrListType;
        if (list == PVR_LIST_PUNCHTHROUGH) {
            header = &g_meshHeaders[MESH_HEADER_TEX_PUNCHTHROUGH];
        } else if (list == PVR_LIST_OPAQUE) {
            header = &g_meshHeaders[MESH_HEADER_TEX_OPAQUE];
        } else {
            header = &g_meshHeaders[MESH_HEADER_TEX_TRANSLUCENT];
        }

        field = g_meshGroupFlags & MESH_GROUP_FIELD_MASK;
        Shc_BitfieldStore(field == 0u ? 4u : (field >> 12), 0x1404u, &header->tsp);

        if (g_meshLightTexFn == Lib_MeshLightTexAlt) {
            *out_fn = emit_set->textured;
        } else {
            *out_fn = emit_set->textured_alt;
        }

        flags_low = (u32)(s32)(s8)(g_meshGroupFlags & 0xffu);
        if ((flags_low & MESH_GROUP_COLOR_FN) == 0u) {
            g_meshColorFn = (u32)(uintptr_t)Lib_MeshUvCopy;
        } else {
            bits = Shc_BitFieldGetU16(0x402u, &g_meshGroupFlags);
            g_meshColorFn = (u32)(uintptr_t)g_meshColorFns[bits];
        }

        g_meshGroupParam = group->param_10;
        header->texture = texture;

        bits = Shc_BitfieldStore((g_meshGroupFlags & MESH_GROUP_KEEP_LIST) != 0u ? 1u : 0u, 0xc01u, &header->tsp);
        bits = Shc_BitFieldGetU16(0x704u, &g_meshGroupFlags);
        Shc_BitfieldStore(bits, 0xd04u, &header->tsp);
    }

    Shc_BitfieldStore(draw_set == 3u ? 0u : 1u, 0x1a02u, &header->pcw);
    Shc_BitfieldStore((material_flags & MATERIAL_ALPHA) != 0u ? 1u : 0u, 0xb01u, &header->tsp);

    list = g_pvrListType;
    if (list == PVR_LIST_PUNCHTHROUGH) {
        Lib_VtxListSelectPunchThrough();
    } else if (list == PVR_LIST_OPAQUE) {
        Lib_VtxListSelectOpaque();
    } else {
        Lib_VtxListSelectTranslucent();
        if ((g_meshGroupFlags & MESH_GROUP_ADDITIVE) != 0u) {
            /* destination blend = One */
            header->tsp = (header->tsp & ~0x1c000000u) | 0x04000000u;
            no_shadow = MESH_DRAW_NO_SHADOW;
        } else {
            /* destination blend = inverse source alpha */
            header->tsp = (header->tsp & ~0x1c000000u) | 0x14000000u;
        }
    }

    g_meshUseAltVertexFns = (g_meshGroupFlags & MESH_GROUP_ALT_VERTEX) != 0u ? 1 : 0;
    if (g_meshUseAltVertexFns == 0) {
        g_meshVertexFns[0] = (u32)(uintptr_t)Lib_MeshTriTest0;
        g_meshVertexFns[1] = (u32)(uintptr_t)Lib_MeshTriTest1;
        g_meshVertexFns[2] = (u32)(uintptr_t)Lib_MeshTriTest2;
    } else {
        g_meshVertexFns[0] = (u32)(uintptr_t)Lib_MeshTriTest0Store;
        g_meshVertexFns[1] = (u32)(uintptr_t)Lib_MeshTriTest1Store;
        g_meshVertexFns[2] = (u32)(uintptr_t)Lib_MeshTriTest2Store;
    }

    /* the shadow bit is cleared for MESH_DRAW_NO_SHADOW */
    if (no_shadow == 0u) {
        header->pcw |= PVR_PCW_SHADOW;
    } else {
        header->pcw &= ~PVR_PCW_SHADOW;
    }

    Lib_PolyHeaderEmit(header);
}
