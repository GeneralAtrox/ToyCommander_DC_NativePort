#include "game.h"

/* Returns the text after the next character. A multi-byte font decodes a Shift-JIS code; any other font
 * takes one byte, sign-extended, as the code. */
const char *Lib_FontNextChar(LibFont *font, const char *text, s32 *outCode)
{
    if (font->encoding == FONT_ENCODING_MULTIBYTE) {
        return Lib_SjisNextChar(outCode, text);
    }

    *outCode = (s32)(s8)*text;
    return text + 1;
}
