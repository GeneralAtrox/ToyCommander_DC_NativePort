#include "game.h"

/* Exponential map: v holds the rotation axis scaled by the angle; writes the unit quaternion to out. */
Quat *Quat_Exp(Quat *out, const Quat *v)
{
    f32 angle;
    f32 sinAngle;
    f32 cosAngle;
    f32 absSin;
    f32 scale;

    angle = sh4_fsqrt_rm(Vec3_LengthSq((const Vec3 *)v));
    sinAngle = sinf(angle);
    cosAngle = cosf(angle);
    out->w = cosAngle;

    absSin = (sinAngle < 0.0f) ? -sinAngle : sinAngle;
    if (absSin < 1e-6f) {
        /* Angle is effectively zero: the vector part is already the (scaled) axis. */
        out->x = v->x;
        out->y = v->y;
        out->z = v->z;
    } else {
        scale = sinAngle / angle;
        out->x = v->x * scale;
        out->y = v->y * scale;
        out->z = v->z * scale;
    }

    return out;
}
