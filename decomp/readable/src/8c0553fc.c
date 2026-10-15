#include "game.h"

/* The alpha class a blend source gives: translucent when PVR_TSP_USE_ALPHA is set, else opaque. */
static s32 blend_alpha_class(u32 tsp)
{
    if ((tsp & PVR_TSP_USE_ALPHA) != 0) {
        return PVR_ALPHA_TRANSLUCENT;
    }
    return PVR_ALPHA_OPAQUE;
}

/* has_alpha 1 is punch-through; any other non-zero value is translucent. */
static s32 texture_alpha_class(const SpriteTexture *texture)
{
    if (texture->has_alpha == 1) {
        return PVR_ALPHA_PUNCHTHROUGH;
    }
    if (texture->has_alpha != 0) {
        return PVR_ALPHA_TRANSLUCENT;
    }
    return PVR_ALPHA_OPAQUE;
}

/* The shading mode picks which alpha source decides the list. */
static s32 shading_alpha_class(u32 tsp, s32 texture_class, s32 blend_class)
{
    u32 shading = tsp & PVR_TSP_SHADING_MASK;

    if (shading == PVR_TSP_SHADING_DECAL || shading == PVR_TSP_SHADING_MODULATE) {
        return texture_class;
    }
    if (shading == PVR_TSP_SHADING_DECAL_ALPHA) {
        return blend_class;
    }
    return texture_class & blend_class;
}

/* Puts a polygon header on the PowerVR list its blending needs (opaque, punch-through or translucent), records
 * that list in its PCW, and emits the header. */
void PvrHeader_Submit(PvrPolyHeader *header)
{
    u32 pcw = header->pcw & ~PVR_PCW_LIST_BITS;
    u32 tsp = header->tsp;
    s32 list = PVR_LIST_OPAQUE;

    if ((tsp & PVR_TSP_DST_MASK) == PVR_TSP_DST_INV_SRC_ALPHA) {
        s32 texture_class = PVR_ALPHA_OPAQUE;
        s32 blend_class = blend_alpha_class(tsp);
        s32 alpha_class;

        if ((pcw & PVR_PCW_TEXTURE) != 0) {
            SpriteTexture *texture = header->texture;

            if (texture == NULL) {
                pcw &= ~PVR_PCW_TEXTURE;
            } else if ((tsp & PVR_TSP_IGNORE_TEX_ALPHA) == 0) {
                texture_class = texture_alpha_class(texture);
            }
        }

        alpha_class = shading_alpha_class(tsp, texture_class, blend_class);
        if (alpha_class == PVR_ALPHA_PUNCHTHROUGH && (tsp & PVR_TSP_SRC_MASK) == PVR_TSP_SRC_SRC_ALPHA) {
            list = PVR_LIST_PUNCHTHROUGH;
        } else if (alpha_class != PVR_ALPHA_OPAQUE) {
            list = PVR_LIST_TRANSLUCENT;
        }
    } else if ((tsp & PVR_TSP_DST_MASK) != 0) {
        list = PVR_LIST_TRANSLUCENT;
    }

    if (list == PVR_LIST_TRANSLUCENT) {
        pcw |= PVR_PCW_LIST_TRANSLUCENT;
        g_pvrListType = PVR_LIST_TRANSLUCENT;
        Lib_VtxListSelectTranslucent();
    } else if (list == PVR_LIST_PUNCHTHROUGH) {
        pcw |= PVR_PCW_LIST_PUNCHTHROUGH;
        g_pvrListType = PVR_LIST_PUNCHTHROUGH;
        Lib_VtxListSelectPunchThrough();
    } else {
        g_pvrListType = PVR_LIST_OPAQUE;
        Lib_VtxListSelectOpaque();
    }

    header->pcw = pcw;
    Lib_PolyHeaderEmit(header);
}
