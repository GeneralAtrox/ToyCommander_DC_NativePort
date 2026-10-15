#include "game.h"

/* Returns the glyph for code in font (the active font when font is NULL). Fonts with an SDK encoding look
 * their glyph up in the library; a builtin font has its glyph array, and codes past its end have no glyph. */
FontGlyph *Font_GetGlyph(TextFont *font, s32 code)
{
    if (font == NULL) {
        font = g_activeFont;
    }
    if (font->encoding != FONT_ENCODING_NONE) {
        return (FontGlyph *)Lib_FontGlyphGet((LibFont *)font, code);
    }
    if (code >= (s32)font->glyph_count) {
        return NULL;
    }
    return &font->glyphs[code];
}
