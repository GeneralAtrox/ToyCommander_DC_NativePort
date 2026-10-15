#include "game.h"

/* Draws one name-entry key label. The key that is selected (g_nameEntryKey) gets the highlight colour; the
 * others get argb. The overlay font is set to scale 1.2 for the selected key and 1.0 otherwise. */
void NameEntry_DrawKey(u32 argb, u32 hilite_argb, s32 key, u32 align, const char *label, f32 x, f32 y, f32 depth)
{
    TextFont *font = g_overlayFont;

    if (g_nameEntryKey == key) {
        if (font == NULL) {
            font = (TextFont *)&g_defaultTextFont;
        }
        FONT_EX(font)->color = hilite_argb;
        Font_Select(g_overlayFont, 1.1999999f, 0.0f, 0.0f);
    } else {
        Font_SetColor(font, argb);
        Font_Select(g_overlayFont, 1.0f, 0.0f, 0.0f);
    }

    Font_DrawTextRotated(0, align, label, x, y, depth);
}
