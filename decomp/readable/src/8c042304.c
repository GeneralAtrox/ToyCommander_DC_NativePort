#include "game.h"

/* out = a + b, component-wise. Each component is read before it is written, so out may alias a or b. */
Vec3 *SplineVec_Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    return out;
}
