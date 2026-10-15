#include "game.h"

/* out = v * scale, component by component. v is read fully before out is written, so out may be v. */
Vec3 *SplineVec_Scale(Vec3 *out, const Vec3 *v, f32 scale)
{
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    out->x = x * scale;
    out->y = y * scale;
    out->z = z * scale;
    return out;
}
