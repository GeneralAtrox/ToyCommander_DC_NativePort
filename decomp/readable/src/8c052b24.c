#include "game.h"

/* Draws text with the active font, its top left at (x, y) in screen pixels. An x or y of -32768 centres the
 * text on that axis. Drawing stops at the clip edge; the glyph depth is set for the text and then restored. */
void Font_DrawText(const char *text, f32 x, f32 y, f32 depth)
{
    TextFont *font;
    f32 saved_depth;
    f32 half_size;
    f32 pen_x;
    f32 pen_y;
    f32 width;
    f32 advance;
    s32 code;

    if (x > g_clipMaxX) {
        return;
    }
    if (y > g_clipMaxY) {
        return;
    }

    font = g_activeFont;
    if ((s32)font->glyph_count <= 0 && font->encoding == FONT_ENCODING_NONE) {
        return;
    }
    if (text == NULL || *text == '\0') {
        return;
    }

    saved_depth = g_spriteDepthAlpha;
    g_textDrawing = 1;
    g_spriteDepthAlpha = depth;

    if (x == -32768.0f) {
        half_size = g_screenWidth * 0.5f;
        x = half_size - Font_GetTextWidth(text) * 0.5f;
    }
    if (y == -32768.0f) {
        half_size = g_screenHeight * 0.5f;
        y = half_size - *(f32 *)((u8 *)font + 0x14) * 0.5f;
    }

    pen_x = floorf(x + 0.5f);
    pen_y = floorf(y + 0.5f);

    while (*text != '\0') {
        text = Font_NextChar(text, &code);
        if (code <= FONT_SPACE_CODE) {
            advance = *(f32 *)((u8 *)font + 0x24);
        } else {
            Font_GetGlyphSize(NULL, code, &width, NULL);
            if (pen_x + width > g_clipMaxX) {
                break;
            }
            Font_DrawGlyph(code, pen_x, pen_y);
            advance = width;
        }
        pen_x = pen_x + advance;
        pen_x = pen_x + *(f32 *)((u8 *)font + 0x20);
    }

    g_spriteDepthAlpha = saved_depth;
    g_lastGlyphTexture = NULL;
    g_textDrawing = 0;
}
