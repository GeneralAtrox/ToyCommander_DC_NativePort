#include "game.h"

static void Material_SetColor(ColorRgbF *color, f32 r, f32 g, f32 b)
{
    color->r = r;
    color->g = g;
    color->b = b;
}

/* Sets up the three override materials (red, yellow, black). Each is cleared first; then it gets the flags
 * and the colours it uses, and the values it does not set stay zero. */
void Materials_InitOverrides(void)
{
    Material *red;
    Material *yellow;
    Material *black;

    Mesh_InstallUvFns();

    red = &g_overrideRed;
    Mem_Zero(red, (u32)sizeof(Material));
    red->flags = MATERIAL_COLOR0 | MATERIAL_COLOR1 | MATERIAL_VALUE30;
    Material_SetColor(&red->color0, 1.0f, 0.0f, 0.0f);
    Material_SetColor(&red->color1, 1.0f, 0.0f, 0.0f);

    yellow = &g_overrideYellow;
    Mem_Zero(yellow, (u32)sizeof(Material));
    yellow->flags = MATERIAL_COLOR0 | MATERIAL_COLOR1 | MATERIAL_VALUE30;
    Material_SetColor(&yellow->color0, 1.0f, 1.0f, 0.0f);
    Material_SetColor(&yellow->color1, 1.0f, 1.0f, 0.0f);

    black = &g_overrideBlack;
    Mem_Zero(black, (u32)sizeof(Material));
    black->flags = MATERIAL_COLOR0 | MATERIAL_COLOR1 | MATERIAL_ALPHA | MATERIAL_VALUE30;
    Material_SetColor(&black->color0, 0.0f, 0.0f, 0.0f);
    Material_SetColor(&black->color1, 0.0f, 0.0f, 0.0f);
    black->alpha = 1.0f;
}
