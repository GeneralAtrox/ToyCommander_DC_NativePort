#include "game.h"

/* v -= sub, component by component. Returns v. */
Vec3 *Vec3_SubFrom(Vec3 *v, const Vec3 *sub)
{
    /* Read all of sub before writing v: the two may overlap. */
    Vec3 delta = *sub;

    v->x = v->x - delta.x;
    v->y = v->y - delta.y;
    v->z = v->z - delta.z;
    return v;
}
