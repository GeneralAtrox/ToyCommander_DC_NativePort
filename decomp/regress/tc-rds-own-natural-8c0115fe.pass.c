#include "game.h"

/* Stores (x, y, z) into out and returns out. The original takes x, y, z in fr4..fr6 and out in r4 (Ghidra's
 * signature lists them as param_1..param_4 in that order); the prototype lists them in natural order. */
f32 *CamVec_Set(f32 *out, f32 x, f32 y, f32 z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
    return out;
}
