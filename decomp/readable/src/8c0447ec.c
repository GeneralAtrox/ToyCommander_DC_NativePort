#include "game.h"

/* Stores -v in out and returns out. The components are read first so that out may be the same as v. */
Vec3 *Vec3_Negate(Vec3 *out, const Vec3 *v)
{
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    out->x = -x;
    out->y = -y;
    out->z = -z;
    return out;
}
