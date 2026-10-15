#include "game.h"

/* Adds add to v component-wise, in place, and returns v. */
Vec3 *CollVec_AddTo(Vec3 *v, const Vec3 *add)
{
    v->x = v->x + add->x;
    v->y = v->y + add->y;
    v->z = v->z + add->z;
    return v;
}
