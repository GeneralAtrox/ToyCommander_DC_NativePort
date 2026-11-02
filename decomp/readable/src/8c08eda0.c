#include "game.h"

/* Compares two name strings (sort/compare callback); forwards to Str_CompareEntry. */
s32 Str_CompareNames(u32 firstEntry, u32 secondEntry)
{
    return Str_CompareEntry((const char *)(uintptr_t)firstEntry, (const char *)(uintptr_t)secondEntry);
}
