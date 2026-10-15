#include "game.h"

/* Returns the text after the next character and stores its code in *code. A LibFont decodes the
 * next character itself; a font without one takes the raw byte. */
const char *Font_NextChar(const char *text, s32 *code)
{
    TextFont *font = g_activeFont;

    if (font->encoding != FONT_ENCODING_NONE) {
        return Lib_FontNextChar((LibFont *)font, text, code);
    }
    *code = (s32)(u8)text[0];
    return text + 1;
}
