#include "game.h"

/* Sets all three components of *out to value and returns out. */
Vec3 *Vec3_Splat(Vec3 *out, f32 value)
{
    out->x = value;
    out->y = value;
    out->z = value;
    return out;
}
