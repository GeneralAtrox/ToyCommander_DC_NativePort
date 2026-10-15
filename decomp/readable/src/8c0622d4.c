#include "game.h"

/* Returns 1 when all three components of a and b are equal, 0 otherwise. */
s32 Vec3_Equal(const Vec3 *a, const Vec3 *b)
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
