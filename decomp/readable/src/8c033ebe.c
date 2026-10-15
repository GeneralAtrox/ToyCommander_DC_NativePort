#include "game.h"

/* Stores the three components into out and returns out. */
Vec3 *Vec3_Init(Vec3 *out, f32 x, f32 y, f32 z)
{
    out->z = z;
    out->y = y;
    out->x = x;
    return out;
}
