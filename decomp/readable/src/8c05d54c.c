#include "game.h"

/* Scales v by 'scale' into out and returns out. All three components are read before any is written, so out may alias v. */
Vec3 *CollVec_Scale(Vec3 *out, const Vec3 *v, f32 scale)
{
    f32 x = v->x * scale;
    f32 y = v->y * scale;
    f32 z = v->z * scale;

    out->z = z;
    out->y = y;
    out->x = x;
    return out;
}
