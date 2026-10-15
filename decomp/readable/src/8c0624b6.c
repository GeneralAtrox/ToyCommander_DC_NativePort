#include "game.h"

/* Sets m to the rotation Ry * Rx * Rz, built from the three Euler angles. */
void Mat3_FromEuler(Mat3 *m, s32 angle_x, s32 angle_y, s32 angle_z)
{
    Mat3 rot_xz;
    Mat3 rot_axis;

    Mat3_SetRotX(&rot_axis, angle_x);
    Mat3_SetRotZ(m, angle_z);
    Mat3_Mul(&rot_xz, &rot_axis, m);
    Mat3_SetRotY(&rot_axis, angle_y);
    Mat3_Mul(m, &rot_axis, &rot_xz);
}
