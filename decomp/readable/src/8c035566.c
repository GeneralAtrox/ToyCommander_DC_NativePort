#include "game.h"

/* out = v * scale, component-wise. All three components are read before any is written, so out may alias v. */
Vec3 *ShapeVec_Scale(Vec3 *out, const Vec3 *v, f32 scale)
{
    f32 x = v->x * scale;
    f32 y = v->y * scale;
    f32 z = v->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
