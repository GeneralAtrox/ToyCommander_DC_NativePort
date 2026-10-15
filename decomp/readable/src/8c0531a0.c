#include "game.h"

/* Releases the text strings of a font. A NULL font means the active font.
 * Does nothing when the font has no encoding (nothing was loaded). */
void Font_ReleaseText(TextFont *font, const char *text)
{
    TextFont *target = font;

    if (target == NULL) {
        target = g_activeFont;
    }
    if (target->encoding == FONT_ENCODING_NONE) {
        return;
    }
    Lib_FontReleaseString((LibFont *)target, text);
}
