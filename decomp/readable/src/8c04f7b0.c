#include "game.h"

/* Compares two strings ignoring case: copies both into scratch buffers, uppercases the copies, then compares them. */
s32 Str_CompareNoCase(const char *a, const char *b)
{
    char a_copy[256];
    char b_copy[256];

    Shc_StrCpyUnaligned(a_copy, a, (u32)(uintptr_t)a);
    Shc_StrCpyUnaligned(b_copy, b, (u32)(uintptr_t)a);
    Str_ToUpper(a_copy);
    Str_ToUpper(b_copy);
    return Str_Compare(a_copy, b_copy);
}
