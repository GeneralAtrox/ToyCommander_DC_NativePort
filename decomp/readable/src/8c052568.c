#include "game.h"

/* Sets a font's gap and space width (a zero argument leaves its value alone) and makes it the active font.
 * A zero scale only recomputes the scaled gap and space width; otherwise Font_SetScale applies the scale. */
void Font_Select(TextFont *font, f32 scale, f32 gap, f32 space_width)
{
    if (font == NULL) {
        font = &g_defaultTextFont;
    }
    if (gap != 0.0f) {
        font->gap = gap;
    }
    if (space_width != 0.0f) {
        font->space_width = space_width;
    }
    if (scale != 0.0f) {
        Font_SetScale(font, scale);
    } else {
        font->gap_scaled = font->gap * font->scale;
        font->space_scaled = font->space_width * font->scale;
    }
    g_activeFont = font;
}
