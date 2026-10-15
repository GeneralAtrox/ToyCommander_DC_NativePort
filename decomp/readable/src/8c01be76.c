#include "game.h"

/* Round x up to the next multiple of 4 (x itself if already aligned). */
u32 Math_AlignUp4(u32 x)
{
    return (x + 3u) & ~3u;
}
