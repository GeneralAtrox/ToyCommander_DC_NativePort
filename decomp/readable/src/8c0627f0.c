#include "game.h"

/* out = a - b, component by component. out may be the same matrix as a or b. */
Mat3 *Mat3_Sub(Mat3 *out, const Mat3 *a, const Mat3 *b)
{
    s32 row;

    for (row = 0; row < 3; row++) {
        out->row[row].x = a->row[row].x - b->row[row].x;
        out->row[row].y = a->row[row].y - b->row[row].y;
        out->row[row].z = a->row[row].z - b->row[row].z;
    }
    return out;
}
