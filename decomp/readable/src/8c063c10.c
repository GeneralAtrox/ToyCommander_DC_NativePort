#include "game.h"

/* Converts a rotation quaternion to an axis and an angle in ANGLE_FULL_TURN units. The axis is the normalised
 * vector part. A quaternion with a zero vector part gives angle 0 about +Z. */
AxisAngle *Quat_ToAxisAngle(AxisAngle *out, const Quat *q)
{
    f32 lengthSq;
    f32 halfAngle;
    f32 length;
    f32 invLength;
    f32 x;
    f32 y;
    f32 z;
    f32 angle;

    lengthSq = Vec3_LengthSq((const Vec3 *)q);
    if (lengthSq > 0.0f) {
        halfAngle = Math_Acos(q->w);
        length = sh4_fsqrt_rm(lengthSq);

        /* Read the components before writing any output, in case out and q overlap. */
        x = q->x;
        y = q->y;
        z = q->z;
        invLength = 1.0f / length;
        out->axis.x = x * invLength;
        out->axis.y = y * invLength;
        out->axis.z = z * invLength;

        /* angle = 2 * acos(w) in units of a full turn: 0x10000 / (2 * pi) = 10430.378 per radian. */
        angle = halfAngle * 2.0f;
        angle = angle * 10430.378f;
        out->angle = sh4_ftrc(angle);
    } else {
        out->axis.x = 0.0f;
        out->axis.y = 0.0f;
        out->axis.z = 1.0f;
        out->angle = 0;
    }

    return out;
}
