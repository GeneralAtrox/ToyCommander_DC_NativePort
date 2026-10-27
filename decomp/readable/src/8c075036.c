#include "game.h"

/* Textured mesh light. out[LIB_LIGHT_OUT_BASE] is ambient + diffuse (it modulates the texel);
 * out[LIB_LIGHT_OUT_OFFSET] is the material's colour terms, faded by the material's blend value. */
void Lib_MeshLightTexAlt(ColorRgbF *out, const Vec3 *pos, const Vec3 *normal)
{
    ColorRgbF lit[LIB_LIGHT_OUT_COUNT] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };
    ColorRgbF *added = &out[LIB_LIGHT_OUT_OFFSET];
    ColorRgbF *modulate = &out[LIB_LIGHT_OUT_BASE];
    const ColorRgbF *ambient;
    Material *material;
    u32 flags;
    f32 blend;
    f32 keep;

    material = g_curMaterial;
    flags = material->flags;
    blend = material->value30;

    Lights_ShadeVertex(lit, pos, normal);

    material = g_curMaterial;
    ambient = &LIB_AMBIENT_LIGHT;

    modulate->r = ambient->r + lit[LIB_LIGHT_DIFFUSE].r;
    modulate->g = ambient->g + lit[LIB_LIGHT_DIFFUSE].g;
    modulate->b = ambient->b + lit[LIB_LIGHT_DIFFUSE].b;

    if ((flags & MATERIAL_COLOR0) == 0) {
        added->r = 0.0f;
        added->g = 0.0f;
        added->b = 0.0f;
    } else {
        added->r = ambient->r * material->color0.r;
        added->g = ambient->g * material->color0.g;
        added->b = ambient->b * material->color0.b;
    }

    if ((flags & MATERIAL_COLOR1) != 0) {
        added->r = sh4_fmac(material->color1.r, lit[LIB_LIGHT_DIFFUSE].r, added->r);
        added->g = sh4_fmac(material->color1.g, lit[LIB_LIGHT_DIFFUSE].g, added->g);
        added->b = sh4_fmac(material->color1.b, lit[LIB_LIGHT_DIFFUSE].b, added->b);
    }

    keep = 1.0f - blend;
    added->r = added->r * keep;
    added->g = added->g * keep;
    added->b = added->b * keep;

    modulate->r = modulate->r * blend;
    modulate->g = modulate->g * blend;
    modulate->b = modulate->b * blend;

    if ((flags & MATERIAL_COLOR2) != 0) {
        added->r = sh4_fmac(material->color2.r, lit[LIB_LIGHT_SPECULAR].r, added->r);
        added->g = sh4_fmac(material->color2.g, lit[LIB_LIGHT_SPECULAR].g, added->g);
        added->b = sh4_fmac(material->color2.b, lit[LIB_LIGHT_SPECULAR].b, added->b);
    }
}
