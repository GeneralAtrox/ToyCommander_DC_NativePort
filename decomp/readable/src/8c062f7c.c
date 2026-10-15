#include "game.h"

/* Adjugate: out = transpose of the cofactor matrix of m, so m * out = det(m) * identity.
 * All of m is read before out is written, so out may be m itself. */
Mat3 *Mat3_Adjugate(Mat3 *out, const Mat3 *m)
{
    f32 m00 = m->row[0].x;
    f32 m01 = m->row[0].y;
    f32 m02 = m->row[0].z;
    f32 m10 = m->row[1].x;
    f32 m11 = m->row[1].y;
    f32 m12 = m->row[1].z;
    f32 m20 = m->row[2].x;
    f32 m21 = m->row[2].y;
    f32 m22 = m->row[2].z;

    f32 m11_m22 = m11 * m22;
    f32 m12_m21 = m12 * m21;
    f32 adj00 = m11_m22 - m12_m21;

    f32 m02_m21 = m02 * m21;
    f32 m01_m22 = m01 * m22;
    f32 adj01 = m02_m21 - m01_m22;

    f32 m01_m12 = m01 * m12;
    f32 m02_m11 = m02 * m11;
    f32 adj02 = m01_m12 - m02_m11;

    f32 m12_m20 = m12 * m20;
    f32 m10_m22 = m10 * m22;
    f32 adj10 = m12_m20 - m10_m22;

    f32 m00_m22 = m00 * m22;
    f32 m02_m20 = m02 * m20;
    f32 adj11 = m00_m22 - m02_m20;

    f32 m02_m10 = m02 * m10;
    f32 m00_m12 = m00 * m12;
    f32 adj12 = m02_m10 - m00_m12;

    f32 m10_m21 = m10 * m21;
    f32 m11_m20 = m11 * m20;
    f32 adj20 = m10_m21 - m11_m20;

    f32 m01_m20 = m01 * m20;
    f32 m00_m21 = m00 * m21;
    f32 adj21 = m01_m20 - m00_m21;

    f32 m00_m11 = m00 * m11;
    f32 m01_m10 = m01 * m10;
    f32 adj22 = m00_m11 - m01_m10;

    out->row[0].x = adj00;
    out->row[0].y = adj01;
    out->row[0].z = adj02;
    out->row[1].x = adj10;
    out->row[1].y = adj11;
    out->row[1].z = adj12;
    out->row[2].x = adj20;
    out->row[2].y = adj21;
    out->row[2].z = adj22;

    return out;
}
