#include "game.h"

/* out = a - b, component by component. All inputs are read before out is written, so out may alias a or b. */
Vec3 *Vec3_Diff(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;

    out->x = dx;
    out->y = dy;
    out->z = dz;
    return out;
}
