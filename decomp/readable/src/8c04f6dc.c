#include "game.h"

/* Swaps the two bytes that a and b point to. */
void Mem_SwapU8(u8 *a, u8 *b)
{
    u8 bValue;
    u8 aValue;

    bValue = *b;
    aValue = *a;
    *a = bValue;
    *b = aValue;
}
