#include "game.h"

/* Makes font the default font by copying the whole sheet into g_defaultFont.
 * A NULL font, or one without a texture, is rejected and returns 0. */
s32 Font_SetDefault(const FontSheet *font)
{
    if (font == NULL) {
        return 0;
    }
    if (font->texture == NULL) {
        return 0;
    }
    Mem_Copy(&g_defaultFont, font, sizeof(FontSheet));
    return 1;
}
