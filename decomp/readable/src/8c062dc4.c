#include "game.h"

/* Determinant of a 3x3 matrix, expanded along the first row. The add and subtract
 * order is kept from the original so the float result is bit-identical. */
f32 Mat3_Determinant(const Mat3 *m)
{
    const Vec3 *row0 = &m->row[0];
    const Vec3 *row1 = &m->row[1];
    const Vec3 *row2 = &m->row[2];
    f32 det;

    det = row1->x * row2->y * row0->z;
    det = sh4_fmac(row2->z, row0->x * row1->y, det);
    det = sh4_fmac(row1->z, row2->x * row0->y, det);
    det = det - row2->x * row1->y * row0->z;
    det = det - row0->y * row1->x * row2->z;
    det = det - row1->z * row2->y * row0->x;
    return det;
}
