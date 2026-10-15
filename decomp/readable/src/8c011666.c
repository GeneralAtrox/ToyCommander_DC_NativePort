#include "game.h"

/* v += add * scale, component by component. Returns v. */
Vec3 *CamVec_AddScaled(Vec3 *v, const Vec3 *add, f32 scale)
{
    v->x = scale * add->x + v->x;
    v->y = scale * add->y + v->y;
    v->z = scale * add->z + v->z;
    return v;
}
