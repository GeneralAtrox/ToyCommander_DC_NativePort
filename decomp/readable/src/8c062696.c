#include "game.h"

/* dst = src * s, component by component (one row of a Mat3). */
static void ScaleRow(Vec3 *dst, const Vec3 *src, f32 s)
{
    dst->x = src->x * s;
    dst->y = src->y * s;
    dst->z = src->z * s;
}

/* Scales row i of m by scale component i. Each scale component is read just before its row is written,
 * as in the original code. */
Mat3 *Mat3_ScaleRows(Mat3 *out, const Mat3 *m, const Vec3 *scale)
{
    f32 sx = scale->x;
    ScaleRow(&out->row[0], &m->row[0], sx);

    f32 sy = scale->y;
    ScaleRow(&out->row[1], &m->row[1], sy);

    f32 sz = scale->z;
    ScaleRow(&out->row[2], &m->row[2], sz);

    return out;
}
