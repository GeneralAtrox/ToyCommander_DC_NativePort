#include "game.h"

/* Moves each channel of dst towards src by weight (fused multiply-add, as the original's fmac). */
static void Material_BlendColor(ColorRgbF *dst, const ColorRgbF *src, f32 weight)
{
    dst->r = sh4_fmac(weight, src->r - dst->r, dst->r);
    dst->g = sh4_fmac(weight, src->g - dst->g, dst->g);
    dst->b = sh4_fmac(weight, src->b - dst->b, dst->b);
}

/* Sets the material, alpha and light functions for drawing a mesh group and returns its texture.
 * A material override (g_materialOverride) is blended into g_blendedMaterial by
 * g_materialOverrideWeight, each value only when the override has its flag. */
SpriteTexture *Mesh_BeginGroup(const MeshGroup *group)
{
    Material *blend = &g_blendedMaterial;
    const Material *material_override;
    SpriteTexture *texture;
    Material *current;
    f32 weight = 0.0f;
    f32 one_minus_weight = 0.0f;

    g_meshTriFacing = 0;
    g_meshGroupFlags = group->flags;
    texture = group->texture;
    material_override = g_materialOverride;

    if (material_override != 0 && g_materialOverrideWeight > 0.0f && material_override->flags != 0) {
        weight = g_materialOverrideWeight > 1.0f ? 1.0f : g_materialOverrideWeight;

        *blend = *group->material;
        g_curMaterial = blend;

        if ((material_override->flags & MATERIAL_COLOR0) != 0) {
            if (texture == 0 || (blend->flags & MATERIAL_VALUE30) != 0) {
                Material_BlendColor(&blend->color0, &material_override->color0, weight);
            } else {
                blend->color0 = material_override->color0;
            }
        }

        if ((material_override->flags & MATERIAL_COLOR1) != 0) {
            if (texture == 0 || (blend->flags & MATERIAL_VALUE30) != 0) {
                Material_BlendColor(&blend->color1, &material_override->color1, weight);
            } else {
                blend->color1 = material_override->color1;
            }
        }

        one_minus_weight = 1.0f - weight;

        if ((material_override->flags & MATERIAL_COLOR2) != 0) {
            if ((blend->flags & MATERIAL_COLOR2) == 0) {
                blend->color2.r = material_override->color2.r * weight;
                blend->color2.g = material_override->color2.g * weight;
                blend->color2.b = material_override->color2.b * weight;
                blend->color2_power = material_override->color2_power;
            } else {
                Material_BlendColor(&blend->color2, &material_override->color2, weight);
                blend->color2_power = sh4_fmac(one_minus_weight, blend->color2_power,
                                               material_override->color2_power * weight);
            }
        }

        if ((material_override->flags & MATERIAL_ALPHA) != 0) {
            if ((blend->flags & MATERIAL_ALPHA) == 0) {
                blend->alpha = 1.0f;
            }
            blend->alpha = sh4_fmac(one_minus_weight, blend->alpha,
                                    material_override->alpha * weight);
        }

        if ((material_override->flags & MATERIAL_VALUE30) != 0) {
            if ((blend->flags & MATERIAL_VALUE30) == 0) {
                blend->value30 = 1.0f;
            }
            blend->value30 = sh4_fmac(one_minus_weight, blend->value30,
                                      material_override->value30 * weight);
        }

        blend->flags = blend->flags | material_override->flags;
    } else {
        g_curMaterial = group->material;
    }

    g_vtxAlpha = 1.0f;
    g_materialAlphaArgb = PVR_OFFSET_ARGB_NONE;
    g_pvrListType = PVR_LIST_OPAQUE;

    /* A translucent material gives the sprite its alpha byte; nearly opaque ones stay opaque. */
    current = g_curMaterial;
    if ((current->flags & MATERIAL_ALPHA) != 0) {
        f32 alpha = current->alpha;

        if (MATERIAL_ALPHA_OPAQUE_MIN > alpha) {
            g_vtxAlpha = alpha;
            if (alpha > MATERIAL_ALPHA_ZERO_MAX) {
                s32 alpha_byte = sh4_ftrc(alpha * 256.0f);
                g_materialAlphaArgb = (u32)alpha_byte << COLOR_ALPHA_SHIFT;
            } else {
                g_materialAlphaArgb = 0;
            }
            g_pvrListType = PVR_LIST_TRANSLUCENT;
        }
    }

    if (texture != 0) {
        if ((g_meshGroupFlags & MESH_GROUP_ALT_LIGHT) != 0) {
            g_meshLightTexFn = Lib_MeshLightTexFlat;
        } else if ((g_curMaterial->flags & MATERIAL_VALUE30) != 0) {
            g_meshLightTexFn = Lib_MeshLightTexAlt;
        } else {
            g_meshLightTexFn = Lib_MeshLightTexVertex;
        }
    } else {
        if ((g_meshGroupFlags & MESH_GROUP_ALT_LIGHT) != 0) {
            g_meshLightFn = Lib_MeshLightFlat;
        } else {
            g_meshLightFn = Lib_MeshLightVertex;
        }
    }

    return texture;
}
