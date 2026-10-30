#include "game.h"

/* Returns the glyph of a SDK font for a code. If the font has none yet, renders one into the next free slot,
   counts it and sizes it. NULL when the font has no glyph array, is full, or the glyph could not be rendered.
   The callers read r4 after the call: the original leaves its scan position there (see each return). */
void *Lib_FontGlyphGet(LibFont *font, s32 code)
{
    FontGlyph *glyph = font->glyphs;
    s32 count = (s32)font->glyph_count;
    s32 i;
    u32 rendered;
    u32 callee_r5;

    if (glyph == NULL) {
        sh4_set_r(4, (u32)(uintptr_t)font);
        sh4_set_r(5, (u32)code);
        return NULL;
    }

    /* The next free slot is the one after the last glyph. */
    for (i = 0; i < count; i++) {
        if (glyph->code == code) {
            sh4_set_r(4, (u32)(count - i));
            sh4_set_r(5, (u32)code);
            return glyph;
        }
        glyph++;
    }

    if (count >= LIB_FONT_MAX_GLYPHS) {
        sh4_set_r(4, 0u);
        sh4_set_r(5, (u32)code);
        return NULL;
    }

    if (font->encoding == LIB_FONT_ENCODING_PLAIN) {
        rendered = Lib_FontRenderGlyph(glyph, font->encoding, code);
    } else {
        rendered = Lib_FontRenderGlyphBold(glyph, font->encoding, code);
    }
    /* The renderer's r5 at its return is left in r5 on every path below. */
    callee_r5 = sh4_r(5);

    if (rendered == 0) {
        sh4_set_r(4, 0u);
        sh4_set_r(5, callee_r5);
        return NULL;
    }

    font->glyph_count = font->glyph_count + 1u;
    Glyph_ComputeSize(glyph, font->scale);
    sh4_set_r(4, (u32)(uintptr_t)glyph);
    sh4_set_r(5, callee_r5);
    return glyph;
}
