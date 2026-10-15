#include "game.h"

/* Releases a font's glyphs and frees its glyph array. A NULL font means the builtin font. */
void Font_Free(TextFont *font)
{
    TextFont *target = font;

    if (target == NULL) {
        target = &g_defaultTextFont;
    }
    Font_ReleaseGlyphs(target);
    if (target->glyphs != NULL) {
        Mem_FreeAligned(target->glyphs);
        target->glyphs = NULL;
    }
}
