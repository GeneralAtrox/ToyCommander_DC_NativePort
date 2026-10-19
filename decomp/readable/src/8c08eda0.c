#include "game.h"

/* Thin wrapper: compares two string entries and discards the result. */
void fn_8c08eda0(u32 param_r4, u32 param_r5)
{
    const char *first = (const char *)(uintptr_t)param_r4;
    const char *second = (const char *)(uintptr_t)param_r5;

    (void)Str_CompareEntry(first, second);
}
