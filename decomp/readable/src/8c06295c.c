#include "game.h"

/* Scales every row of m by 1/|row 0|, writing the result to out. */
Mat3 *Mat3_ScaleByInvLength(Mat3 *out, const Mat3 *m)
{
    f32 lengthSq;
    f32 invLength;

    lengthSq = Vec3_LengthSq((const Vec3 *)m);
    invLength = sh4_fsrra(lengthSq);
    return Mat3_Scale(out, m, invLength);
}
