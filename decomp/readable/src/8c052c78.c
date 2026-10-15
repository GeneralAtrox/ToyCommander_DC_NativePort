#include "game.h"

/* Draws a string along a line at angle (0x10000 per turn) starting at the pen position (x, y). align moves the
 * text relative to (x, y) first (Font_GetTextQuad). A glyph advances the pen by its width along the line, then
 * by the font's character spacing; a space or control code advances by the font's space spacing instead. */
void Font_DrawTextRotated(s32 angle, u32 align, const char *text, f32 x, f32 y, f32 depth)
{
    TextFont *font = g_activeFont;
    f32 sin_angle;
    f32 cos_angle;
    Vec2 dir;
    f32 saved_depth;
    f32 char_spacing;
    f32 space_spacing;
    f32 char_step_x;
    f32 char_step_y;
    f32 space_step_x;
    f32 space_step_y;
    TextQuad quad;
    f32 pen_x;
    f32 pen_y;
    f32 glyph_width;
    f32 advance_x;
    f32 advance_y;
    s32 code;

    /* TextFont has no names for the spacing words at 0x20 (per character) and 0x24 (per space). */
    if ((s32)font->glyph_count <= 0 && font->encoding == FONT_ENCODING_NONE) {
        return;
    }
    if (text == NULL || *text == 0) {
        return;
    }

    sh4_fsca(0u - (u32)angle, &sin_angle, &cos_angle);
    dir.x = cos_angle;
    dir.y = sin_angle;

    saved_depth = g_spriteDepthAlpha;
    g_textDrawing = 1;
    g_spriteDepthAlpha = depth;

    char_spacing = *(f32 *)((u8 *)font + 0x20);
    space_spacing = *(f32 *)((u8 *)font + 0x24);
    char_step_x = dir.x * char_spacing;
    char_step_y = dir.y * char_spacing;
    space_step_x = dir.x * space_spacing;
    space_step_y = dir.y * space_spacing;

    /* The text is aligned about its first corner when it is centred, right or bottom aligned, or when x is the
     * -32768 sentinel. */
    if (x == -32768.0f || y == -32768.0f || align != 0u) {
        Font_GetTextQuad(&quad, angle, align, text, x, y);
        x = quad.corners[0].x;
        y = quad.corners[0].y;
    }

    pen_x = floorf(x + 0.5f);
    pen_y = floorf(y + 0.5f);

    while (*text != 0) {
        text = Font_NextChar(text, &code);
        if (code > FONT_SPACE_CODE) {
            Font_GetGlyphSize(NULL, code, &glyph_width, NULL);
            advance_x = dir.x * glyph_width;
            advance_y = dir.y * glyph_width;
            Font_DrawGlyphRotated(code, &dir, pen_x, pen_y);
            pen_x = pen_x + advance_x;
            pen_y = pen_y + advance_y;
        } else {
            pen_x = pen_x + space_step_x;
            pen_y = pen_y + space_step_y;
        }
        pen_x = pen_x + char_step_x;
        pen_y = pen_y + char_step_y;
    }

    g_spriteDepthAlpha = saved_depth;
    g_lastGlyphTexture = NULL;
    g_textDrawing = 0;
}
