#include "game.h"

/* Decodes the Shift-JIS character at text into *outCode (a lead byte 0x80..0x9f takes the next byte too)
 * and returns the position after it. */
const char *Lib_SjisNextChar(s32 *outCode, const char *text)
{
    const u8 *p = (const u8 *)text;
    u32 code = *p;

    p++;
    if (code >= LIB_SJIS_LEAD_MIN && code <= LIB_SJIS_LEAD_MAX) {
        code = (code << 8) | (u32)*p;
        p++;
    }

    *outCode = (s32)code;
    return (const char *)p;
}
