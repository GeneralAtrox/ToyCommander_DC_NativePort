#include "game.h"

/* Clears the sign bit (fabs only touches the bits). */
static f32 Abs_f32(f32 x)
{
    union {
        f32 f;
        u32 u;
    } bits;

    bits.f = x;
    bits.u &= 0x7fffffffu;
    return bits.f;
}

/* One quaternion component from a diagonal sum of the matrix: 0.5 * sqrt(|sum|). */
static f32 Quat_ComponentFromSum(f32 sum)
{
    return sh4_fsqrt_rm(Abs_f32(sum)) * 0.5f;
}

/* Builds the quaternion for a rotation matrix, then normalizes it. Each component comes from one diagonal
 * sum; the signs of x, y and z are fixed from the off-diagonal terms. The stores happen in the same order as
 * the reads, so out and m may overlap as they did in the original. */
void Quat_FromMat3(Quat *out, const Mat3 *m)
{
    out->w = Quat_ComponentFromSum(m->row[0].x + m->row[1].y + m->row[2].z + 1.0f);
    out->x = Quat_ComponentFromSum(m->row[0].x - m->row[1].y - m->row[2].z + 1.0f);
    out->y = Quat_ComponentFromSum(-m->row[0].x + m->row[1].y - m->row[2].z + 1.0f);
    out->z = Quat_ComponentFromSum(-m->row[0].x - m->row[1].y + m->row[2].z + 1.0f);

    if (m->row[2].y > m->row[1].z) {
        out->x = -out->x;
    }
    if (m->row[0].z > m->row[2].x) {
        out->y = -out->y;
    }
    if (m->row[1].x > m->row[0].y) {
        out->z = -out->z;
    }

    Quat_Normalize(out, out);
}
