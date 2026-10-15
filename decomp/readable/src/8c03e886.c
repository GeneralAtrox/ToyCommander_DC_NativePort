#include "game.h"

/* Moves a y coordinate down one text line (the default font's glyph height) and returns the new y in fr0. */
void Text_NextLineY(f32 unused_x, f32 y)
{
    f32 next_y;

    (void)unused_x;
    next_y = y + g_defaultFont.glyph_h;
    sh4_set_fr(5, next_y);
    sh4_set_fr(0, next_y);
}
