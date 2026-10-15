#include "game.h"

/* Formats into a local buffer and draws the result at (x, y); nothing is drawn if formatting fails. */
void Text_Printf(f32 x, f32 y, const char *fmt, ...)
{
    char text[TEXT_PRINTF_BUFFER];
    va_list args;
    s32 result;

    va_start(args, fmt);
    result = vsprintf(text, fmt, args);
    va_end(args);
    if (result != -1) {
        Text_Draw(text, x, y);
    }
}
