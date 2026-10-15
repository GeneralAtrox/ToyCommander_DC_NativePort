#include "game.h"

/* Looks up the string for text_id and lays it out in the box (x0, y0)-(x1, y1) at the given scale. */
void TextBox_Show(s32 text_id, s32 x0, s32 y0, s32 x1, s32 y1, f32 scale)
{
    const char *text = g_textStrings[text_id];

    TextBox_Layout(text, (f32)x0, (f32)y0, (f32)x1, (f32)y1, scale);
}
