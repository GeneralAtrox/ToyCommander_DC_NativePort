#include "game.h"

// Swaps the two float values in place.
void Math_SwapF32(f32 *a, f32 *b)
{
    f32 temp;

    temp = *a;
    *a = *b;
    *b = temp;
}
