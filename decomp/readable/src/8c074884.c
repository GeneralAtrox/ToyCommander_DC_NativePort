#include "game.h"

/* Returns the glyph of a SDK font for a code. If the font has none yet, renders one into the next free slot,
 * counts it and sizes it. NULL when the font has no glyph array, is full, or the glyph could not be rendered. */
void *Lib_FontGlyphGet(LibFont *font, s32 code)
{
    FontGlyph *glyph = font->glyphs;
    s32 count = (s32)font->glyph_count;
    s32 i;
    u32 rendered;

    if (glyph == NULL) {
        return NULL;
    }

    /* The next free slot is the one after the last glyph. */
    for (i = 0; i < count; i++) {
        if (glyph->unknown_24 == (u32)code) {
            return glyph;
        }
        glyph++;
    }

    if (count >= LIB_FONT_MAX_GLYPHS) {
        return NULL;
    }

    if (font->encoding == LIB_FONT_ENCODING_PLAIN) {
        rendered = Lib_FontRenderGlyph(glyph, font->encoding, code);
    } else {
        rendered = Lib_FontRenderGlyphBold(glyph, font->encoding, code);
    }

    if (rendered == 0) {
        return NULL;
    }

    font->glyph_count = font->glyph_count + 1u;
    Glyph_ComputeSize(glyph, font->scale);
    return glyph;
}
