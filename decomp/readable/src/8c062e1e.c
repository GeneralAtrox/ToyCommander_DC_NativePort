#include "game.h"

/* Writes the transpose of m to out. Each off-diagonal pair is read before either is written, so out may be m. */
Mat3 *Mat3_Transpose(Mat3 *out, const Mat3 *m)
{
    f32 upper;
    f32 lower;

    out->row[0].x = m->row[0].x;
    out->row[1].y = m->row[1].y;
    out->row[2].z = m->row[2].z;

    upper = m->row[0].y;
    lower = m->row[1].x;
    out->row[0].y = lower;
    out->row[1].x = upper;

    upper = m->row[0].z;
    lower = m->row[2].x;
    out->row[0].z = lower;
    out->row[2].x = upper;

    upper = m->row[1].z;
    lower = m->row[2].y;
    out->row[1].z = lower;
    out->row[2].y = upper;

    return out;
}
