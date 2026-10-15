#include "game.h"

/* Light edge of one colour channel: brighter by LIB_BEVEL_LIGHT_DELTA, saturating at 0xff. */
static u8 Bevel_LightChannel(u32 channel)
{
    if (channel >= 225u) {
        return 0xffu;
    }
    return (u8)(channel + LIB_BEVEL_LIGHT_DELTA);
}

/* Dark edge of one colour channel: 50 darker (LIB_BEVEL_DARK_DELTA); channels up to 50 go to 0. */
static u8 Bevel_DarkChannel(u32 channel)
{
    if (channel <= 50u) {
        return 0u;
    }
    return (u8)(channel - 50u);
}

static u32 Bevel_LightArgb(u32 argb)
{
    u32 red = (argb >> 16) & 0xffu;
    u32 green = (argb >> 8) & 0xffu;
    u32 blue = argb & 0xffu;

    return 0xff000000u | ((u32)Bevel_LightChannel(red) << 16) | ((u32)Bevel_LightChannel(green) << 8)
        | (u32)Bevel_LightChannel(blue);
}

static u32 Bevel_DarkArgb(u32 argb)
{
    u32 red = (argb >> 16) & 0xffu;
    u32 green = (argb >> 8) & 0xffu;
    u32 blue = argb & 0xffu;

    return 0xff000000u | ((u32)Bevel_DarkChannel(red) << 16) | ((u32)Bevel_DarkChannel(green) << 8)
        | (u32)Bevel_DarkChannel(blue);
}

/* Writes one strip vertex at the face depth. r14 is the caller's TA write pointer, handed back before the call. */
static void Bevel_WriteVertex(u32 r14, u32 argb, u32 pcw, f32 x, f32 y)
{
    TaVertexPos vertex;

    vertex.zero = 0.0f;
    vertex.pos.x = x;
    vertex.pos.y = y;
    vertex.pos.z = g_spriteDepthNoAlpha;
    sh4_set_r(14, r14);
    PvrVertex_WriteColor(&vertex, argb, pcw);
}

/* Draws a bevelled box: a face rectangle inside a 1-pixel margin, then the light and dark edges as two vertex
 * strips. LIB_BEVEL_SUNKEN swaps the light and dark edges; LIB_BEVEL_GRADIENT fills the face with a gradient. */
void Lib_DrawBevelBox(u32 style, u32 argb, f32 x0, f32 y0, f32 x1, f32 y1)
{
    const u32 r14 = sh4_r(14);
    const u32 light_argb = Bevel_LightArgb(argb);
    const u32 dark_argb = Bevel_DarkArgb(argb);
    const u32 top_left_argb = (style & LIB_BEVEL_SUNKEN) != 0u ? dark_argb : light_argb;
    const u32 bottom_right_argb = (style & LIB_BEVEL_SUNKEN) != 0u ? light_argb : dark_argb;
    const f32 border_left = x0 + 1.0f;
    const f32 border_top = y0 + 1.0f;
    const f32 border_left_inner = border_left + 2.0f;
    const f32 border_top_inner = border_top + 2.0f;
    const f32 border_right = x1 - 2.0f;
    const f32 border_bottom = y1 - 2.0f;

    sh4_set_r(14, r14);
    if ((style & LIB_BEVEL_GRADIENT) == 0u) {
        Draw_RectStrip(argb, x0 + 3.0f, y0 + 3.0f, x1 - 2.0f, y1 - 2.0f);
    } else {
        Draw_GouraudRectNoDepth(0xff000000u, 0xff000000u, argb, argb, x0 + 3.0f, y0 + 3.0f, x1 - 2.0f, y1 - 2.0f);
    }

    /* top and left edges */
    Bevel_WriteVertex(r14, top_left_argb, PVR_PCW_VERTEX, border_left_inner, border_bottom);
    Bevel_WriteVertex(r14, top_left_argb, PVR_PCW_VERTEX, border_left, y1);
    Bevel_WriteVertex(r14, top_left_argb, PVR_PCW_VERTEX, border_left_inner, border_top_inner);
    Bevel_WriteVertex(r14, top_left_argb, PVR_PCW_VERTEX, border_left, border_top);
    Bevel_WriteVertex(r14, top_left_argb, PVR_PCW_VERTEX, border_right, border_top_inner);
    Bevel_WriteVertex(r14, top_left_argb, PVR_PCW_VERTEX_END, x1, border_top);

    /* bottom and right edges */
    Bevel_WriteVertex(r14, bottom_right_argb, PVR_PCW_VERTEX, border_right, border_top_inner);
    Bevel_WriteVertex(r14, bottom_right_argb, PVR_PCW_VERTEX, x1, border_top);
    Bevel_WriteVertex(r14, bottom_right_argb, PVR_PCW_VERTEX, border_right, border_bottom);
    Bevel_WriteVertex(r14, bottom_right_argb, PVR_PCW_VERTEX, x1, y1);
    Bevel_WriteVertex(r14, bottom_right_argb, PVR_PCW_VERTEX, border_left_inner, border_bottom);
    Bevel_WriteVertex(r14, bottom_right_argb, PVR_PCW_VERTEX_END, border_left, y1);
}
