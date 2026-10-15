#include "game.h"

/* Adds add to v, component by component, and returns v.
 * All six inputs are read before the first write, so add may overlap v. */
Vec3 *ContactVec_AddTo(Vec3 *v, const Vec3 *add)
{
    f32 x = v->x + add->x;
    f32 y = v->y + add->y;
    f32 z = v->z + add->z;

    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}
