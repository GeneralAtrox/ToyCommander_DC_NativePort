#include "game.h"

/* Writes the cofactor matrix of m to out: each entry is the signed 2x2 minor left after removing its row and column.
 * All entries are computed before the first write, so out may be m. */
Mat3 *Mat3_Cofactor(Mat3 *out, const Mat3 *m)
{
    f32 c00 = m->row[1].y * m->row[2].z - m->row[1].z * m->row[2].y;
    f32 c01 = m->row[1].z * m->row[2].x - m->row[1].x * m->row[2].z;
    f32 c02 = m->row[1].x * m->row[2].y - m->row[1].y * m->row[2].x;
    f32 c10 = m->row[0].z * m->row[2].y - m->row[0].y * m->row[2].z;
    f32 c11 = m->row[0].x * m->row[2].z - m->row[0].z * m->row[2].x;
    f32 c12 = m->row[0].y * m->row[2].x - m->row[0].x * m->row[2].y;
    f32 c20 = m->row[0].y * m->row[1].z - m->row[0].z * m->row[1].y;
    f32 c21 = m->row[0].z * m->row[1].x - m->row[0].x * m->row[1].z;
    f32 c22 = m->row[0].x * m->row[1].y - m->row[0].y * m->row[1].x;

    out->row[0].x = c00;
    out->row[0].y = c01;
    out->row[0].z = c02;
    out->row[1].x = c10;
    out->row[1].y = c11;
    out->row[1].z = c12;
    out->row[2].x = c20;
    out->row[2].y = c21;
    out->row[2].z = c22;

    return out;
}
