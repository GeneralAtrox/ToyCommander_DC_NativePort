#include "game.h"

/* Compares two strings. Pairs that are both 4-byte aligned go to Str_Compare;
 * otherwise the bytes are compared one at a time (each as a signed char). */
s32 Str_CompareEntry(const char *a, const char *b)
{
    const char *p1;
    const char *p2;
    s32 c1;
    s32 c2;

    if ((((u32)(uintptr_t)a | (u32)(uintptr_t)b) & 3) == 0) {
        return Str_Compare(a, b);
    }

    p1 = a;
    p2 = b;
    for (;;) {
        c1 = (s32)(s8)*p1;
        c2 = (s32)(s8)*p2;
        p1++;
        p2++;
        if (c1 == 0 || c1 != c2) {
            return c1 - c2;
        }
    }
}
