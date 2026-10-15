#include "game.h"

/* Sets all three components of *out to value and returns out. */
Vec3 *CollVec_Splat(Vec3 *out, f32 value)
{
    out->x = value;
    out->z = value;
    out->y = value;
    return out;
}
