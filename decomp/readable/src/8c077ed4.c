#include "game.h"

/* The value a colour channel takes when lightened: its low byte plus 30, or 255 from 225 up. The register keeps the
 * bits above the byte, so the caller masks the byte it needs. */
static u32 brighten_reg(u32 value)
{
    if ((value & 0xffu) >= 225u) {
        return 255u;
    }
    return value + 30u;
}

/* Sets the clip rectangle to the whole screen, then draws the bevelled box behind the resize grip in the window's
 * bottom-right corner: dark edges in the window colour, light edges in the lightened colour. */
void Lib_WindowDrawGripBox(LibWindow *window)
{
    u32 color = window->color;
    u32 entry_r9 = sh4_r(9);
    u32 entry_r10 = sh4_r(10);
    u32 entry_r11 = sh4_r(11);
    u32 entry_r12 = sh4_r(12);
    u32 entry_r13 = sh4_r(13);
    u32 red_reg = brighten_reg(color >> 16);
    u32 green_reg = brighten_reg(color >> 8);
    u32 blue_reg = brighten_reg(color);
    u32 light_color = 0xff000000u;
    f32 right = window->rect[2] - 1.0f;
    f32 bottom = window->rect[3] - 1.0f;
    /* The grip cell is two glyphs square; the + 0.0f turns a -0 result into +0 as the original does. */
    f32 left = right - g_defaultFont.glyph_w * 2.0f + 0.0f;
    f32 top = bottom - g_defaultFont.glyph_h * 2.0f + 0.0f;
    f32 inner_right = right - 1.0f;
    f32 inner_bottom = bottom - 1.0f;
    f32 outer_right = right - 2.0f;
    f32 outer_bottom = bottom - 2.0f;

    light_color |= (red_reg & 0xffu) << 16;
    light_color |= (green_reg & 0xffu) << 8;
    light_color |= blue_reg & 0xffu;

    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    g_clipMaxX = g_screenWidth - 1.0f;
    g_clipMaxY = g_screenHeight - 1.0f;
    sh4_set_r(9, blue_reg);
    sh4_set_r(10, green_reg);
    sh4_set_r(11, red_reg);
    sh4_set_r(12, color >> 8);
    sh4_set_r(13, color);
    /* The clip routine also takes the four float arguments the original leaves in fr4..fr7. */
    ((void (*)(s32, s32, s32, s32, f32, f32, f32, f32))g_clipRectFn)(
        (s32)sh4_ftrc(g_clipMinX), (s32)sh4_ftrc(g_clipMinY),
        (s32)sh4_ftrc(g_clipMaxX), (s32)sh4_ftrc(g_clipMaxY),
        0.0f, g_clipMaxY, g_clipMaxX, 0.0f);

    PvrHeader_Submit(&g_pvrHeaders[4]);

    sh4_set_r(12, (u32)(uintptr_t)Draw_Line2D);
    Draw_Line2D(color, left + 1.0f, inner_bottom, right, inner_bottom);
    Draw_Line2D(color, inner_right, top + 1.0f, inner_right, inner_bottom);

    sh4_set_r(9, blue_reg & 0xffu);
    sh4_set_r(10, (green_reg & 0xffu) << 8);
    sh4_set_r(13, light_color);
    Draw_Line2D(light_color, left, outer_bottom, left, bottom + 1.0f);
    Draw_Line2D(light_color, left + 1.0f, outer_bottom, inner_right, outer_bottom);
    Draw_Line2D(light_color, outer_right, outer_bottom, outer_right, top);
    Draw_Line2D(light_color, inner_right, top, right + 1.0f, top);

    sh4_set_r(9, entry_r9);
    sh4_set_r(10, entry_r10);
    sh4_set_r(11, entry_r11);
    sh4_set_r(12, entry_r12);
    sh4_set_r(13, entry_r13);
}
