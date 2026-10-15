#include "game.h"

/* Component-wise sum out = a + b. Reads both inputs before writing, so out may alias a or b. */
Vec3 *CornerVec3_Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    f32 x = a->x + b->x;
    f32 y = a->y + b->y;
    f32 z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
