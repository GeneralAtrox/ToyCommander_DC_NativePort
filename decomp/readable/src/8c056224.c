#include "game.h"

/* Width in pixels of a string drawn with g_currentFont: its length in characters times the glyph width. */
f32 Text_GetWidth(const char *text)
{
    FontSheet *font;
    u32 length;
    f32 width;

    if (text == NULL) {
        return 0.0f;
    }

    length = strlen(text);
    width = (f32)(s32)length;
    if ((s32)length < 0) {
        width = width + 4294967296.0f;
    }

    font = g_currentFont;
    return width * font->glyph_w;
}
