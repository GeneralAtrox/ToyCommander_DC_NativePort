#include "game.h"

/* Blends the rotations of two matrices along the shorter quaternion arc. */
void Mat3_Slerp(Mat3 *out, const Mat3 *from, const Mat3 *to, f32 t)
{
    Quat from_quat;
    Quat to_quat;
    Quat blend_quat;
    Quat *blended;
    f32 dot;

    Quat_FromMat3(&from_quat, from);
    Quat_FromMat3(&to_quat, to);
    dot = Quat_Dot(&from_quat, &to_quat);
    if (dot < 0.0f) {
        to_quat.x = -to_quat.x;
        to_quat.y = -to_quat.y;
        to_quat.z = -to_quat.z;
        to_quat.w = -to_quat.w;
    }
    blended = Quat_Slerp(&blend_quat, &from_quat, &to_quat, t);
    Mat3_FromQuat(out, blended);
}
