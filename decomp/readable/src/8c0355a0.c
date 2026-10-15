#include "game.h"

/* v += add, component by component. Returns v. */
Vec3 *ShapeVec_AddTo(Vec3 *v, const Vec3 *add)
{
    v->x = v->x + add->x;
    v->y = v->y + add->y;
    v->z = v->z + add->z;
    return v;
}
