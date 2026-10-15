#include "game.h"

/* Appends text to the end of the global log buffer. Always returns 1. */
s32 Log_Append(const char *text)
{
    strcat(g_logBuffer, text);
    return 1;
}
