#include "game.h"

/* Decodes the Shift-JIS character at text into *outCode (a lead byte 0x80..0x9f takes the next byte too)
 * and returns the position after it. */
const char *Lib_SjisNextChar(s32 *outCode, const char *text)
{
    const u8 *cursor = (const u8 *)text;
    u32 code = *cursor;

    cursor++;
    if (code >= LIB_SJIS_LEAD_MIN && code <= LIB_SJIS_LEAD_MAX) {
        code = (code << 8) | (u32)*cursor;
        cursor++;
    }

    *outCode = (s32)code;
    sh4_set_r(5, (u32)(uintptr_t)cursor);
    return (const char *)cursor;
}
