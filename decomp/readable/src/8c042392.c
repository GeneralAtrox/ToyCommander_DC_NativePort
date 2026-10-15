#include "game.h"

/* Returns 1 if both vectors have exactly equal x, y and z components, else 0. */
s32 SplineVec_Equal(const Vec3 *a, const Vec3 *b)
{
    if (a->x != b->x) {
        return 0;
    }
    if (a->y != b->y) {
        return 0;
    }
    if (a->z != b->z) {
        return 0;
    }
    return 1;
}
