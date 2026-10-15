#include "game.h"

/* Upper-cases a copy of the string at n and a copy of a, then compares the first b bytes of the two. The copies
 * share one scratch block, laid out as the original stack frame: a's copy at +8, the other copy at +0x108. */
s32 Str_CompareNoCaseN(u32 n, const char *a, const char *b)
{
    char scratch[0x210];
    char *copy = scratch + 0x8;
    char *upper = scratch + 0x108;

    Shc_StrCpyUnaligned(upper, (const char *)(uintptr_t)n, n);
    Str_ToUpper(upper);
    Shc_StrCpyUnaligned(copy, a, 0);
    Str_ToUpper(copy);
    return strncmp(upper, copy, (u32)(uintptr_t)b);
}
