#include "game.h"

/* Rotation matrix of the quaternion q. Each row of out is a column of the usual
 * rotation matrix, so out holds the transpose of it. */
Mat3 *Mat3_FromQuat(Mat3 *out, const Quat *q)
{
    f32 x = q->x;
    f32 y = q->y;
    f32 z = q->z;
    f32 w = q->w;
    f32 x2 = 2.0f * x;
    f32 y2 = 2.0f * y;
    f32 z2 = 2.0f * z;
    f32 xx2 = x2 * x;
    f32 yy2 = y2 * y;
    f32 zz2 = z2 * z;
    f32 xy2 = x2 * y;
    f32 xz2 = x2 * z;
    f32 yz2 = y2 * z;
    f32 wx2 = w * x2;
    f32 wy2 = w * y2;
    f32 wz2 = w * z2;

    out->row[0].x = 1.0f - yy2 - zz2;
    out->row[0].y = xy2 + wz2;
    out->row[0].z = xz2 - wy2;
    out->row[1].x = xy2 - wz2;
    out->row[1].y = 1.0f - xx2 - zz2;
    out->row[1].z = yz2 + wx2;
    out->row[2].x = xz2 + wy2;
    out->row[2].y = yz2 - wx2;
    out->row[2].z = 1.0f - xx2 - yy2;
    return out;
}
