#include "game.h"

/* strcmp: skips the bytes the strings share, then returns the difference of the first bytes that differ
 * (or of a's byte and the end of b). The bytes are signed. */
s32 Str_Compare(const char *a, const char *b)
{
    while (*b != '\0' && *a == *b) {
        a++;
        b++;
    }
    return (s32)(s8)*a - (s32)(s8)*b;
}
