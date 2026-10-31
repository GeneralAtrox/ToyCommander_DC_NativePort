#include "game.h"

/* Thin wrapper: compares two string entries and discards the result. */
void Str_CompareNames(u32 firstEntry, u32 secondEntry)
{
    const char *first = (const char *)(uintptr_t)firstEntry;
    const char *second = (const char *)(uintptr_t)secondEntry;

    (void)Str_CompareEntry(first, second);
}
