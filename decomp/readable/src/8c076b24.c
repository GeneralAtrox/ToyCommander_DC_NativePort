#include "game.h"

/* Returns the longest string's length among the entries, scaled by the default font's glyph width. */
f32 Lib_ListBoxTextWidth(const char **texts, s32 count)
{
    s32 maxLength = 0;
    s32 i;
    s32 length;
    f32 glyphWidth;

    if (texts != NULL) {
        for (i = 0; i < count; i++) {
            length = (s32)strlen(texts[i]);
            if (length > maxLength) {
                maxLength = length;
            }
        }
    }

    glyphWidth = g_defaultFont.glyph_w;
    return (f32)maxLength * glyphWidth;
}
