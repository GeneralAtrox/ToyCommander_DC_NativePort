#include "game.h"

/* Flat-lit mesh colour: the output is the current material's diffuse colour (color1). pos and normal are unused. */
void Lib_MeshLightFlat(ColorRgbF *out, const Vec3 *pos, const Vec3 *normal)
{
    Material *material;

    (void)pos;
    (void)normal;

    material = g_curMaterial;
    out->r = material->color1.r;
    out->g = material->color1.g;
    out->b = material->color1.b;
}
