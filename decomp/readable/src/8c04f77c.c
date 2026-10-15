#include "game.h"

/* Upper-cases the letters of a NUL-terminated string in place; returns s. */
char *Str_ToUpper(char *s)
{
    char *p = s;

    while (*p != '\0') {
        u8 c = (u8)*p;

        if ((g_ctypeTable[c] & CTYPE_LOWER) != 0) {
            *p = (char)(c - 0x20);
        }
        p++;
    }
    return s;
}
