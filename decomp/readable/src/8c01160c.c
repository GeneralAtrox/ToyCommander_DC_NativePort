#include "game.h"

/* Writes v * scale to out, component-wise. All of v is read before out is written, so out may alias v. */
Vec3 *CamVec_Scale(Vec3 *out, const Vec3 *v, f32 scale)
{
    f32 x = v->x * scale;
    f32 y = v->y * scale;
    f32 z = v->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
