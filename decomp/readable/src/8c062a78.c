#include "game.h"

/* out = m with every element rounded up to the next integer. Each element is read before it is written, so out may be m. */
Mat3 *Mat3_Ceil(Mat3 *out, const Mat3 *m)
{
    s32 row;

    for (row = 0; row < 3; row++) {
        out->row[row].x = ceilf(m->row[row].x);
        out->row[row].y = ceilf(m->row[row].y);
        out->row[row].z = ceilf(m->row[row].z);
    }
    return out;
}
