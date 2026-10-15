#include "game.h"

/* Releases the glyph of each character in text; control codes (<= space) are skipped. */
void Lib_FontReleaseString(LibFont *font, const char *text)
{
    const char *cursor = text;
    s32 code;

    while (*cursor != '\0') {
        cursor = Lib_FontNextChar(font, cursor, &code);
        if (code > ' ') {
            Lib_FontGlyphRelease(font, code);
        }
    }
}
