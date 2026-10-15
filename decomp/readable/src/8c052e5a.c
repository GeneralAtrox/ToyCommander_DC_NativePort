#include "game.h"

/* Width of a string drawn with the active font. Each character adds its advance, then the font's spacing.
 * Control characters and the space use the font's space width (at +0x24) rather than a glyph. */
f32 Font_GetTextWidth(const char *text)
{
    TextFont *font;
    f32 width = 0.0f;
    f32 advance;
    f32 glyph_width = 0.0f;
    s32 code = 0;

    if (text == NULL) {
        return width;
    }

    font = g_activeFont;
    while (*text != '\0') {
        text = Font_NextChar(text, &code);

        if (code > FONT_SPACE_CODE) {
            Font_GetGlyphSize(NULL, code, &glyph_width, NULL);
            advance = glyph_width;
        } else {
            advance = *(f32 *)((u8 *)font + 0x24);
        }

        width = width + advance;
        width = width + *(f32 *)((u8 *)font + 0x20);
    }

    return width;
}
