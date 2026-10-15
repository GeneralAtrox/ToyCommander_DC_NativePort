#include "game.h"

/* Releases the glyph textures of a font and empties its glyph list. A NULL font means the builtin font.
 * Own glyph arrays (FONT_ENCODING_NONE) release every glyph texture; a LibFont frees each glyph texture
 * that is set, and in PVR render mode it frees the surface first. */
void Font_ReleaseGlyphs(TextFont *font)
{
    TextFont *target = font;
    FontGlyph *glyph;
    s32 remaining;

    if (target == NULL) {
        target = (TextFont *)&g_defaultTextFont;
    }
    if (target->glyphs == NULL) {
        return;
    }

    glyph = target->glyphs;
    if (target->encoding == FONT_ENCODING_NONE) {
        remaining = (s32)target->glyph_count;
        for (; remaining > 0; remaining--) {
            TexturePool_LimitRef((s32)(uintptr_t)glyph->texture);
            Texture_Release(glyph->texture);
            glyph++;
        }
    } else {
        remaining = (s32)target->glyph_count;
        for (; remaining > 0; remaining--) {
            if (glyph->texture != NULL) {
                if (g_renderMode == RENDER_MODE_PVR) {
                    Texture_FreeSurface(glyph->texture);
                }
                Mem_FreeAligned(glyph->texture);
            }
            glyph++;
        }
    }

    target->glyph_count = 0;
}
