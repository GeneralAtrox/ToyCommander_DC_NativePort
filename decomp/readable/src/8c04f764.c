#include "game.h"

/* Formats the float with the date format string into the shared g_intText buffer and returns that buffer. */
char *Str_FromFloat(f32 value)
{
    char *text = g_intText;
    const char *format = g_strDateFormat + 0x10;
    u32 valueBits = *(u32 *)&value;

    sprintf(text, format, valueBits);
    return text;
}
