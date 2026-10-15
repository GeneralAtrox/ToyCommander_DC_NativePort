#include "game.h"

/* out = a - b, component by component. */
Vec3 *CamVec_Diff(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    return out;
}
