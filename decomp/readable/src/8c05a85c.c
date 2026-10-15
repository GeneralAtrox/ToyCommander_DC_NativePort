#include "game.h"

/* out = v * scale, component-wise. All three inputs are read before any
   output is written, so out may be the same vector as v. */
Vec3 *ContactVec_Scale(Vec3 *out, const Vec3 *v, f32 scale)
{
    f32 x;
    f32 y;
    f32 z;

    x = v->x;
    y = v->y;
    z = v->z;

    out->x = x * scale;
    out->y = y * scale;
    out->z = z * scale;
    return out;
}
