#include "game.h"

/* Two transforms are equal when their positions match exactly and their rotation matrices are equal. */
s32 Transform_Equal(const Transform *a, const Transform *b)
{
    if (a->pos.x != b->pos.x || a->pos.y != b->pos.y || a->pos.z != b->pos.z) {
        return 0;
    }
    return Mat3_Equal(&a->rot, &b->rot) != 0;
}
