#include "game.h"

/* out = a - b, component by component. Each output component only reads the matching input
 * component, so out may alias a or b. */
Vec3 *ContactVec_Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    return out;
}
