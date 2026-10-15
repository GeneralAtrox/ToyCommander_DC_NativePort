#include "game.h"

/* Multiplies v by the transpose of m: each output component is v dotted with one column of m. */
Vec3 *Mat3_MulVec3Transposed(Vec3 *out, const Mat3 *m, const Vec3 *v, f32 unused_fr4, f32 unused_fr5, f32 unused_fr6, f32 pass_fr7)
{
    f32 x;
    f32 y;
    f32 z;

    (void)unused_fr4;
    (void)unused_fr5;
    (void)unused_fr6;
    (void)pass_fr7;
    x = Vec3_DotXyz(v, m->row[0].x, m->row[1].x, m->row[2].x);
    y = Vec3_DotXyz(v, m->row[0].y, m->row[1].y, m->row[2].y);
    z = Vec3_DotXyz(v, m->row[0].z, m->row[1].z, m->row[2].z);
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}
