#include "game.h"

/* Returns a - b. Subtracts as unsigned so that overflow wraps instead of being undefined. */
s32 Math_SubInt(s32 a, s32 b)
{
    return (s32)((u32)a - (u32)b);
}
