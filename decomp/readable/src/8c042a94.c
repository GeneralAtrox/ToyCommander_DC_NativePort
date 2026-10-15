#include "game.h"

/* Brings an angle that has overshot a half turn back into -32768..32768. */
static s32 Mat3_WrapAngle(s32 angle)
{
    if (angle > 32768) {
        return angle - 0x10000;
    }
    if (angle < -32768) {
        return angle + 0x10000;
    }
    return angle;
}

/* Scales an Euler angle by t and truncates it to an integer. */
static s32 Mat3_ScaleAngle(s32 angle, f32 t)
{
    f32 scaled = (f32)angle * t;

    return sh4_ftrc(scaled);
}

/* Rotates from `from` a fraction t of the way towards `to`: the relative rotation to * transpose(from) is taken as
 * Euler angles, those are scaled by t, and the rebuilt rotation is applied to `from`. The result goes to out. */
void Mat3_LerpEuler(Mat3 *out, const Mat3 *from, const Mat3 *to, f32 t)
{
    Mat3 from_transposed;
    Mat3 delta;
    s32 euler_x = 0;
    s32 euler_y = 0;
    s32 euler_z = 0;

    Mat3_Transpose(&from_transposed, from);
    Mat3_Mul(&delta, to, &from_transposed);
    Mat3_ToEuler(&delta, &euler_x, &euler_y, &euler_z);

    euler_y = Mat3_WrapAngle(euler_y);
    euler_z = Mat3_WrapAngle(euler_z);

    Xmtrx_LoadRotYXZ(Mat3_ScaleAngle(euler_z, t),
                     Mat3_ScaleAngle(euler_x, t),
                     Mat3_ScaleAngle(euler_y, t));
    Xmtrx_MulMat3(from);
    Xmtrx_StoreMat3(out);
}
