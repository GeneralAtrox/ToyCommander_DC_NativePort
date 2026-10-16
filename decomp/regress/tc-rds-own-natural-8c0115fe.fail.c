#include "game.h"

/* Control: x and y swapped. */
f32 *CamVec_Set(f32 *out, f32 x, f32 y, f32 z)
{
    out[0] = y;
    out[1] = x;
    out[2] = z;
    return out;
}
