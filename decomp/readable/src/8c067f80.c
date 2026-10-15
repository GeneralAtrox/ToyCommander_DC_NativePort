#include "game.h"

/* Absolute value of a 32-bit signed integer. INT_MIN wraps to itself. */
s32 Math_AbsInt(s32 x)
{
    if (x > 0) {
        return x;
    }
    return (s32)(0u - (u32)x);
}
