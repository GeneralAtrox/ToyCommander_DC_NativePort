#include "game.h"

/* Two matrices are equal when all three rows are equal. Row 0 is compared inline;
   rows 1 and 2 are compared with Vec3_Equal. Stops at the first row that differs. */
s32 Mat3_Equal(const Mat3 *a, const Mat3 *b)
{
    if (a->row[0].x != b->row[0].x || a->row[0].y != b->row[0].y || a->row[0].z != b->row[0].z) {
        return 0;
    }

    if (Vec3_Equal(&a->row[1], &b->row[1]) == 0) {
        return 0;
    }

    if (Vec3_Equal(&a->row[2], &b->row[2]) == 0) {
        return 0;
    }

    return 1;
}
