#include "game.h"

/* Scales each component of v by scale. Reads all three before writing, so out may be v. */
Vec3 *Vec3_MulScalar(Vec3 *out, const Vec3 *v, f32 scale)
{
    f32 x = v->x * scale;
    f32 y = v->y * scale;
    f32 z = v->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
