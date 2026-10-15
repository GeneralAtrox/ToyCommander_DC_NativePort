#include "game.h"

/* Sends one glyph quad as four vertices in strip order (top-left, top-right, bottom-left, bottom-right); the
 * last vertex ends the strip. */
static void draw_glyph_quad(f32 left, f32 top, f32 right, f32 bottom,
                            f32 u0, f32 v0, f32 u1, f32 v1, f32 z, u32 argb)
{
    sh4_set_r(14, sh4_r(14));
    PvrVertex_SendTexCopy(left, top, z, u0, v0, argb, 0xff000000u);
    sh4_set_r(14, sh4_r(14));
    PvrVertex_SendTexCopy(right, top, z, u1, v0, argb, 0xff000000u);
    sh4_set_r(14, sh4_r(14));
    PvrVertex_SendTexCopy(left, bottom, z, u0, v1, argb, 0xff000000u);
    sh4_set_r(14, sh4_r(14));
    PvrVertex_SendTexEndCopy(right, bottom, z, u1, v1, argb, 0xff000000u);
}

/* Draws text with g_currentFont. Each glyph is drawn eight times in the outline colour, one unit around it, and
 * then once in the text colour. Drawing stops at the clip edge. TEXT_CENTER as x or y centres the text on screen. */
void Text_DrawOutlined(const char *text, f32 x, f32 y)
{
    FontSheet *font;
    const char *cursor;
    u32 text_color;
    f32 clip_max;
    f32 outline_z;
    f32 half_screen;
    f32 glyph_w;
    f32 glyph_h;
    f32 cell_u;
    f32 cell_v;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
    u8 ch;
    s32 dx;
    s32 dy;

    if (text == NULL || *text == '\0') {
        return;
    }
    font = g_currentFont;
    if (font == NULL || font->texture == NULL) {
        return;
    }

    text_color = g_textColor;
    clip_max = g_clipMaxX;
    if (g_textExtendClip != 0u) {
        clip_max = clip_max + g_defaultFont.glyph_w;
    }
    outline_z = g_spriteDepthAlpha - 5e-6f;

    sh4_set_r(14, sh4_r(14));
    PvrHeader_Submit(&font->header);

    if (x == TEXT_CENTER) {
        half_screen = g_screenWidth * 0.5f;
        x = half_screen - Text_GetWidth(text) * 0.5f;
    }
    if (y == TEXT_CENTER) {
        y = g_screenHeight * 0.5f - g_defaultFont.glyph_h * 0.5f;
    }
    x = floorf(x + 0.5f);
    y = floorf(y + 0.5f);

    glyph_w = font->glyph_w;
    glyph_h = font->glyph_h;
    cell_u = font->cell_u;
    cell_v = font->cell_v;
    left = x;
    top = y;
    right = x + glyph_w;
    bottom = y + glyph_h;

    cursor = text;
    while (*cursor != '\0') {
        if (right > clip_max) {
            return;
        }
        ch = (u8)*cursor;
        cursor++;

        if (ch > TEXT_FIRST_GLYPH) {
            ch = (u8)(ch - TEXT_FIRST_GLYPH);
            u0 = font->glyph_uv[ch].x;
            v0 = font->glyph_uv[ch].y;
            u1 = u0 + cell_u;
            v1 = v0 + cell_v;

            for (dy = -1; dy <= 1; dy++) {
                for (dx = -1; dx <= 1; dx++) {
                    if (dx != 0 || dy != 0) {
                        draw_glyph_quad(left + (f32)dx, top + (f32)dy,
                                        right + (f32)dx, bottom + (f32)dy,
                                        u0, v0, u1, v1, outline_z, g_textOutlineColor);
                    }
                }
            }
            draw_glyph_quad(left, top, right, bottom,
                            u0, v0, u1, v1, g_spriteDepthAlpha, text_color);
        }

        left = left + glyph_w;
        /* The right edge advances by the glyph height, as the original does. */
        right = right + glyph_h;
    }
}
