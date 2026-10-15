#include "game.h"

/* Removes the glyph with the given code from a LibFont: frees its texture (and the surface too in PVR mode),
 * then moves the last glyph into its slot so the array stays packed. */
void Lib_FontGlyphRelease(LibFont *font, s32 code)
{
    FontGlyph *glyphs;
    FontGlyph *glyph;
    SpriteTexture *texture;
    s32 count;
    s32 i;

    glyphs = font->glyphs;
    if (glyphs == NULL) {
        return;
    }
    count = (s32)font->glyph_count;
    if (count <= 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        glyph = &glyphs[i];
        if ((s32)glyph->unknown_24 != code) {
            continue;
        }
        texture = glyph->texture;
        if (texture != NULL) {
            if (g_renderMode == RENDER_MODE_PVR) {
                Texture_FreeSurface(texture);
            }
            Mem_FreeAligned(texture);
        }
        count = (s32)font->glyph_count;
        if (i < count - 1) {
            *glyph = font->glyphs[count - 1];
        }
        font->glyph_count--;
        return;
    }
}
