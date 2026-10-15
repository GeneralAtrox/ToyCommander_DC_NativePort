#include "game.h"

/* Formats a message from fmt and its arguments, then shows it through Debug_Alert.
 * Nothing is shown when the formatting fails (vsprintf returns -1). */
void Debug_Alertf(const char *fmt, ...)
{
    char message[TEXT_PRINTF_BUFFER];
    va_list args;
    s32 length;

    va_start(args, fmt);
    length = vsprintf(message, fmt, args);
    va_end(args);

    if (length != -1) {
        Debug_Alert(g_errorStream, message, 0u, 0);
    }
}
