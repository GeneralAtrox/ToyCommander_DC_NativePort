#include "game.h"

/* Stores (x, y, z) into *out and returns out. */
Vec3 *CamVec_Set(Vec3 *out, f32 x, f32 y, f32 z)
{
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
