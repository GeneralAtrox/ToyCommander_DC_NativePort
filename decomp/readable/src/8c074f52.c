#include "game.h"

/* Adds the material colour times the light colour, per channel, into out. */
static void Lib_AddLitColor(ColorRgbF *out, const ColorRgbF *materialColor, const ColorRgbF *light)
{
    out->r = sh4_fmac(materialColor->r, light->r, out->r);
    out->g = sh4_fmac(materialColor->g, light->g, out->g);
    out->b = sh4_fmac(materialColor->b, light->b, out->b);
}

/* Lights one vertex with the current material: ambient * color0 (when MATERIAL_COLOR0), then plus
 * color1 * diffuse (MATERIAL_COLOR1) and color2 * specular (MATERIAL_COLOR2). */
void Lib_MeshLightVertex(ColorRgbF *out, const Vec3 *pos, const Vec3 *normal)
{
    ColorRgbF lights[LIB_LIGHT_OUT_COUNT] = {0};
    ColorRgbF ambient;
    const Material *material;
    u32 flags;

    flags = g_curMaterial->flags;
    Lights_ShadeVertex(lights, pos, normal);

    material = g_curMaterial;
    if ((flags & MATERIAL_COLOR0) != 0u) {
        ambient = LIB_AMBIENT_LIGHT;
        out->r = ambient.r * material->color0.r;
        out->g = ambient.g * material->color0.g;
        out->b = ambient.b * material->color0.b;
    } else {
        out->r = 0.0f;
        out->g = 0.0f;
        out->b = 0.0f;
    }

    if ((flags & MATERIAL_COLOR1) != 0u) {
        Lib_AddLitColor(out, &material->color1, &lights[LIB_LIGHT_DIFFUSE]);
    }

    if ((flags & MATERIAL_COLOR2) != 0u) {
        Lib_AddLitColor(out, &material->color2, &lights[LIB_LIGHT_SPECULAR]);
    }
}
