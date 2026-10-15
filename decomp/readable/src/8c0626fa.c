#include "game.h"

/* Multiplies by the reciprocal of the divisor (not a divide per element), as the original does. */
static void Vec3_ScaleByRecip(Vec3 *out, const Vec3 *v, f32 divisor)
{
    f32 recip = 1.0f / divisor;
    f32 x = v->x * recip;
    f32 y = v->y * recip;
    f32 z = v->z * recip;

    out->x = x;
    out->y = y;
    out->z = z;
}

/* Divides each row of m by one component of div: row 0 by div->x, row 1 by div->y, row 2 by div->z. */
Mat3 *Mat3_DivRows(Mat3 *out, const Mat3 *m, const Vec3 *div)
{
    Vec3_ScaleByRecip(&out->row[0], &m->row[0], div->x);
    Vec3_ScaleByRecip(&out->row[1], &m->row[1], div->y);
    Vec3_ScaleByRecip(&out->row[2], &m->row[2], div->z);
    return out;
}
