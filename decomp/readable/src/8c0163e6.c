#include "game.h"

/* Reports a fatal error: formats the caller's message, shows "file(line): message" through Debug_Alert and
 * exits. If the message does not format, a fixed "critical" text replaces it. */
void Debug_Fatalf(const char *file, s32 line, const char *fmt, ...)
{
    char message[0x400];
    char text[0x400];
    va_list args;
    u32 i;
    s32 length;

    va_start(args, fmt);
    length = vsprintf(message, fmt, args);
    va_end(args);

    if (length == -1) {
        for (i = 0; i < sizeof(g_strFatalCriticalFmt); i++) {
            message[i] = g_strFatalCriticalFmt[i];
        }
    }

    sprintf(text, g_strFatalMessageFmt, file, line, message);
    Debug_Alert(g_errorStream, text, 0u, 1);
    App_Exit(1);
}
