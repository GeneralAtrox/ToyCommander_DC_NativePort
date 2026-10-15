#include "game.h"

/* Swaps the two 16-bit values pointed to by a and b. */
void Mem_SwapU16(u16 *a, u16 *b)
{
    u16 bValue = *b;
    u16 aValue = *a;

    *a = bValue;
    *b = aValue;
}
