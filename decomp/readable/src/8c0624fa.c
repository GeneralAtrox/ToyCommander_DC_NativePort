#include "game.h"

/* Euler angles of m as 16-bit binary angles (0x10000 is a full turn; 10430.378 is 0x10000 / 2pi). Near gimbal lock,
 * where the first row's xy length is almost zero, the third angle is 0. */
void Mat3_ToEuler(const Mat3 *m, s32 *out_x, s32 *out_y, s32 *out_z)
{
    const Vec3 *row0 = &m->row[0];
    const Vec3 *row1 = &m->row[1];
    const Vec3 *row2 = &m->row[2];
    f32 xy_len;

    xy_len = sh4_fsqrt_rm(sh4_fmac(row1->y, row1->y, row1->x * row1->x));

    if (out_x != 0) {
        *out_x = sh4_ftrc(Math_Atan2(xy_len, -row1->z) * 10430.378f);
    }
    if (xy_len > 0.0009999999f) {
        if (out_y != 0) {
            *out_y = sh4_ftrc(Math_Atan2(row2->z, row0->z) * 10430.378f);
        }
        if (out_z != 0) {
            *out_z = sh4_ftrc(Math_Atan2(row1->y, row1->x) * 10430.378f);
        }
    } else {
        if (out_y != 0) {
            *out_y = sh4_ftrc(Math_Atan2(row0->x, row0->y) * 10430.378f);
        }
        if (out_z != 0) {
            *out_z = 0;
        }
    }
}
