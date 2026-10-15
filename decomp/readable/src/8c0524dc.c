#include "game.h"

/* Sets the font's scale and re-measures what depends on it: the glyph sizes and tallest glyph height, then the
 * scaled gap and space width. A NULL font is the builtin font. */
void Font_SetScale(TextFont *font, f32 scale)
{
    FontGlyph *glyph;
    s32 glyph_count;
    s32 i;

    if (font == NULL) {
        font = &g_defaultTextFont;
    }
    if (font->scale == scale) {
        return;
    }
    font->scale = scale;

    if (font->glyphs != NULL) {
        if (font->encoding == FONT_ENCODING_NONE || (s32)font->glyph_count > 0) {
            font->line_height = 0.0f;
        }
        glyph_count = (s32)font->glyph_count;
        glyph = font->glyphs;
        for (i = 0; i < glyph_count; i++) {
            Glyph_ComputeSize(glyph, scale);
            if (glyph->height > font->line_height) {
                font->line_height = glyph->height;
            }
            glyph++;
        }
    }

    font->gap_scaled = font->gap * scale;
    font->space_scaled = font->space_width * scale;
}
