#include "game.h"

/* Releases one glyph of a font. A NULL font means the active font. Nothing is done for a font without a loaded
 * encoding. */
void Font_ReleaseGlyph(TextFont *font, s32 code)
{
    if (font == NULL) {
        font = g_activeFont;
    }
    if (font->encoding != FONT_ENCODING_NONE) {
        Lib_FontGlyphRelease((LibFont *)font, code);
    }
}
