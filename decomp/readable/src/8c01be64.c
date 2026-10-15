#include "game.h"

/* Rounds x up to the next even value; an even x is returned unchanged. */
u32 Math_AlignUp2(u32 x)
{
    return (x + 1u) & ~1u;
}
