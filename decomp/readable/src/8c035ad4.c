#include "game.h"

/* Clamps x to the range [-1, 1]. NaN is returned unchanged. */
f32 Math_ClampUnit(f32 x)
{
    f32 upper = 1.0f;
    f32 lower = -upper;

    if (x > upper) {
        return upper;
    }
    if (lower > x) {
        return lower;
    }
    return x;
}
