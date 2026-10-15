#include "game.h"

/* Rounds every element of m down to a whole number (floorf) into out; returns out. */
Mat3 *Mat3_Floor(Mat3 *out, const Mat3 *m)
{
    out->row[0].x = floorf(m->row[0].x);
    out->row[0].y = floorf(m->row[0].y);
    out->row[0].z = floorf(m->row[0].z);
    out->row[1].x = floorf(m->row[1].x);
    out->row[1].y = floorf(m->row[1].y);
    out->row[1].z = floorf(m->row[1].z);
    out->row[2].x = floorf(m->row[2].x);
    out->row[2].y = floorf(m->row[2].y);
    out->row[2].z = floorf(m->row[2].z);
    return out;
}
