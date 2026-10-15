#include "game.h"

/* Sets the glyph size in texels; a NULL font means the default font. */
void Font_SetGlyphSize(FontSheet *font, f32 glyph_w, f32 glyph_h)
{
    if (font == 0) {
        font = &g_defaultFont;
    }
    font->glyph_w = glyph_w;
    font->glyph_h = glyph_h;
}
