#include "game.h"

/* Stores x, y, z into the three fields of *out and returns out. */
Vec3 *Vec3_SetXyz(Vec3 *out, f32 x, f32 y, f32 z)
{
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
