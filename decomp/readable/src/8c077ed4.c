#include "game.h"

/* Brightens one colour channel by 30; values from 225 up saturate at 255. */
static u32 lighten_channel(u32 value)
{
    if (value >= 225u) {
        return 255u;
    }
    return value + 30u;
}

/* Sets the clip rectangle to the whole screen, then draws the bevelled box behind the resize grip in the window's
 * bottom-right corner: dark edges in the window colour, light edges in the lightened colour. */
void Lib_WindowDrawGripBox(LibWindow *window)
{
    u32 color = window->color;
    u32 light_color;
    f32 right = window->rect[2] - 1.0f;
    f32 bottom = window->rect[3] - 1.0f;
    /* The grip cell is two glyphs square; the + 0.0f turns a -0 result into +0 as the original does. */
    f32 left = right - g_defaultFont.glyph_w * 2.0f + 0.0f;
    f32 top = bottom - g_defaultFont.glyph_h * 2.0f + 0.0f;
    f32 inner_right = right - 1.0f;
    f32 inner_bottom = bottom - 1.0f;
    f32 outer_right = right - 2.0f;
    f32 outer_bottom = bottom - 2.0f;

    light_color = 0xff000000u;
    light_color |= lighten_channel((color >> 16) & 0xffu) << 16;
    light_color |= lighten_channel((color >> 8) & 0xffu) << 8;
    light_color |= lighten_channel(color & 0xffu);

    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    g_clipMaxX = g_screenWidth - 1.0f;
    g_clipMaxY = g_screenHeight - 1.0f;
    g_clipRectFn((s32)sh4_ftrc(g_clipMinX), (s32)sh4_ftrc(g_clipMinY),
                 (s32)sh4_ftrc(g_clipMaxX), (s32)sh4_ftrc(g_clipMaxY));

    PvrHeader_Submit(&g_pvrHeaders[4]);

    Draw_Line2D(color, left + 1.0f, inner_bottom, right, inner_bottom);
    Draw_Line2D(color, inner_right, top + 1.0f, inner_right, inner_bottom);
    Draw_Line2D(light_color, left, outer_bottom, left, bottom + 1.0f);
    Draw_Line2D(light_color, left + 1.0f, outer_bottom, inner_right, outer_bottom);
    Draw_Line2D(light_color, outer_right, outer_bottom, outer_right, top);
    Draw_Line2D(light_color, inner_right, top, right + 1.0f, top);
}
