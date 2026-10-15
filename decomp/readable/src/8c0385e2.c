#include "game.h"

/* Adds add into v component-wise and returns v. */
Vec3 *CornerVec3_AddTo(Vec3 *v, const Vec3 *add)
{
    v->x = v->x + add->x;
    v->y = v->y + add->y;
    v->z = v->z + add->z;
    return v;
}
