#include "game.h"

/* Re-orthonormalizes m by converting it to a quaternion and back into out. */
Mat3 *Mat3_Orthonormalize(Mat3 *out, const Mat3 *m)
{
    Quat rot;

    Quat_FromMat3(&rot, m);
    Mat3_FromQuat(out, &rot);
    return out;
}
