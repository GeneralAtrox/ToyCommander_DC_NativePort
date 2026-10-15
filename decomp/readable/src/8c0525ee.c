#include "game.h"

/* Stores the pixel size of the glyph for code in width and height. Either output may be NULL. Leaves both
 * untouched when the font has no glyph for code. */
void Font_GetGlyphSize(TextFont *font, s32 code, f32 *width, f32 *height)
{
    FontGlyph *glyph = Font_GetGlyph(font, code);

    if (glyph == NULL) {
        return;
    }
    if (width != NULL) {
        *width = glyph->width;
    }
    if (height != NULL) {
        *height = glyph->height;
    }
}
