#include "game.h"

/* Writes the negation of every matrix element of m into out and returns out.
 * Each row is read in full before it is written, the same order as the original. */
Mat3 *Mat3_Negate(Mat3 *out, const Mat3 *m)
{
    s32 row;

    for (row = 0; row < 3; row++) {
        Vec3 in = m->row[row];

        out->row[row].x = -in.x;
        out->row[row].y = -in.y;
        out->row[row].z = -in.z;
    }
    return out;
}
