#include "game.h"

/* Sets the glyph vertex colour of a font; a NULL font means the builtin default font. */
void Font_SetColor(TextFont *font, u32 argb)
{
    TextFontEx *target = FONT_EX(font);

    if (font == NULL) {
        target = &g_defaultTextFont;
    }
    target->color = argb;
}
