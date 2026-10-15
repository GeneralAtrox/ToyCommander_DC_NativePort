#include "game.h"

/* out = a - b, component by component. The difference is built in a local first, so out may alias a or b. */
Vec3 *Vec3_Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    Vec3 diff;

    diff.x = a->x - b->x;
    diff.y = a->y - b->y;
    diff.z = a->z - b->z;
    *out = diff;
    return out;
}
