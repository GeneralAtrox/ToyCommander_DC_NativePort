#include "game.h"

/* Adds and then subtracts a copy of v scaled by 1000, which trims the low bits of v's floats. */
void Vec3_Quantize(Vec3 *v)
{
    Vec3 scaled;

    Vec3_Scale(&scaled, v, 1000.0f);
    Vec3_AddTo(v, &scaled);
    Vec3_SubFrom(v, &scaled);
}
