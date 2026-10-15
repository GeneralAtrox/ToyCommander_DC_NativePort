#include "game.h"

/* Sets all three components of *out and returns out. */
Vec3 *SplineVec_Set(Vec3 *out, f32 x, f32 y, f32 z)
{
    out->z = z;
    out->y = y;
    out->x = x;
    return out;
}
