#include "game.h"

/* Adds add to v component by component, in place. Returns v. */
Vec3 *Vec3_AddTo(Vec3 *v, const Vec3 *add)
{
    v->x = v->x + add->x;
    v->y = v->y + add->y;
    v->z = v->z + add->z;
    return v;
}
