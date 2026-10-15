#include "game.h"

/* Swaps the two s32 values that a and b point to. */
void Math_SwapS32(s32 *a, s32 *b)
{
    s32 aValue;
    s32 bValue;

    aValue = *a;
    bValue = *b;
    *a = bValue;
    *b = aValue;
}
