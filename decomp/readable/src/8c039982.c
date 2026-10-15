#include "game.h"

/* Zeroes the first two floats of a tread UV pair and returns the pointer past them. */
f32 *UnitSlots_InitTreadUv(f32 *uv)
{
    uv[0] = 0.0f;
    uv[1] = 0.0f;
    return uv + 2;
}
