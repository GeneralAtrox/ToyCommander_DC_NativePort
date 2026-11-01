#include "game.h"

/* Moves each component of color toward target by weight. */
static void Mesh_BlendColor(ColorRgbF *color, const ColorRgbF *target, f32 weight)
{
    f32 dr = target->r - color->r;
    f32 dg = target->g - color->g;
    f32 db = target->b - color->b;
    f32 r = sh4_fmac(weight, dr, color->r);
    f32 g = sh4_fmac(weight, dg, color->g);
    f32 b = sh4_fmac(weight, db, color->b);
    color->b = b;
    color->g = g;
    color->r = r;
}

/* Starts drawing a mesh group: selects its material (blended with g_materialOverride when one is active),
 * sets the vertex alpha and display list from the material, and picks the vertex light function.
 * Returns the group's texture (NULL = untextured). */
SpriteTexture *Mesh_BeginGroup(const MeshGroup *group)
{
    SpriteTexture *texture;
    const Material *override;
    Material *material;
    MeshLightFn lightFn;

    g_meshTriFacing = 0;
    g_meshGroupFlags = group->flags;
    texture = group->texture;

    override = g_materialOverride;
    if (override == NULL || !(g_materialOverrideWeight > 0.0f) || override->flags == 0) {
        g_curMaterial = group->material;
    } else {
        Material *blended = &g_blendedMaterial;
        f32 weight = g_materialOverrideWeight;
        f32 keep;

        if (weight > 1.0f)
            weight = 1.0f;
        *blended = *group->material;
        g_curMaterial = blended;

        if (override->flags & MATERIAL_COLOR0) {
            if (texture == NULL || (blended->flags & MATERIAL_VALUE30))
                Mesh_BlendColor(&blended->color0, &override->color0, weight);
            else
                blended->color0 = override->color0;
        }
        if (override->flags & MATERIAL_COLOR1) {
            if (texture == NULL || (blended->flags & MATERIAL_VALUE30))
                Mesh_BlendColor(&blended->color1, &override->color1, weight);
            else
                blended->color1 = override->color1;
        }

        keep = 1.0f - weight;
        if (override->flags & MATERIAL_COLOR2) {
            if (blended->flags & MATERIAL_COLOR2) {
                Mesh_BlendColor(&blended->color2, &override->color2, weight);
                blended->color2_power = sh4_fmac(keep, blended->color2_power, override->color2_power * weight);
            } else {
                f32 r = override->color2.r * weight;
                f32 g = override->color2.g * weight;
                f32 b = override->color2.b * weight;
                blended->color2.b = b;
                blended->color2.g = g;
                blended->color2.r = r;
                blended->color2_power = override->color2_power;
            }
        }
        if (override->flags & MATERIAL_ALPHA) {
            if (!(blended->flags & MATERIAL_ALPHA))
                blended->alpha = 1.0f;
            blended->alpha = sh4_fmac(keep, blended->alpha, override->alpha * weight);
        }
        if (override->flags & MATERIAL_VALUE30) {
            if (!(blended->flags & MATERIAL_VALUE30))
                blended->value30 = 1.0f;
            blended->value30 = sh4_fmac(keep, blended->value30, override->value30 * weight);
        }
        blended->flags |= override->flags;
    }

    g_vtxAlpha = 1.0f;
    g_materialAlphaArgb = LIB_ARGB_ALPHA_MASK;
    g_pvrListType = PVR_LIST_OPAQUE;

    material = g_curMaterial;
    if ((material->flags & MATERIAL_ALPHA) && MATERIAL_ALPHA_OPAQUE_MIN > material->alpha) {
        f32 alpha = material->alpha;
        u32 argb = 0;

        g_vtxAlpha = alpha;
        if (alpha > 0.0019599998f)
            argb = (u32)sh4_ftrc(alpha * 256.0f) << COLOR_ALPHA_SHIFT;
        g_materialAlphaArgb = argb;
        g_pvrListType = PVR_LIST_TRANSLUCENT;
    }

    if (texture == NULL) {
        if (g_meshGroupFlags & MESH_GROUP_ALT_LIGHT)
            g_meshLightFn = Lib_MeshLightFlat;
        else
            g_meshLightFn = Lib_MeshLightVertex;
    } else {
        if (g_meshGroupFlags & MESH_GROUP_ALT_LIGHT)
            lightFn = Lib_MeshLightTexFlat;
        else if (g_curMaterial->flags & MATERIAL_VALUE30)
            lightFn = Lib_MeshLightTexAlt;
        else
            lightFn = Lib_MeshLightTexVertex;
        g_meshLightTexFn = lightFn;
    }
    return texture;
}
