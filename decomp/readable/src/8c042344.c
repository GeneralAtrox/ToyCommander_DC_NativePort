#include "game.h"

/* v -= sub, component by component. Returns v. */
Vec3 *SplineVec_SubFrom(Vec3 *v, const Vec3 *sub)
{
    v->x = v->x - sub->x;
    v->y = v->y - sub->y;
    v->z = v->z - sub->z;
    return v;
}
