#include "game.h"

/* Sets the overlay font to the world font with a positive id, keeping a copy of it as the saved font. */
void Overlay_SetFont(s32 font_id)
{
    TextFont *font;

    if (font_id <= 0) {
        return;
    }

    font = World_GetFont(font_id);
    g_overlayFontSaved = font;
    g_overlayFont = font;
}
