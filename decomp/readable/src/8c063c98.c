#include "game.h"

static f32 fabs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Log of a unit quaternion: the vector part scaled to the rotation angle, with w = 0.
 * When the angle is too small to divide by sin(angle), the vector part is copied as it is. */
Quat *Quat_Log(Quat *out, const Quat *q)
{
    f32 theta;
    f32 sin_theta;
    f32 scale;

    if (fabs_f32(q->w) < 1.0f) {
        theta = Math_Acos(q->w);
        sin_theta = sinf(theta);
        /* Negated so that a NaN sine takes the scaled branch, as in the original. */
        if (!(fabs_f32(sin_theta) < 0.0001f)) {
            scale = theta / sin_theta;
            out->x = q->x * scale;
            out->y = q->y * scale;
            out->z = q->z * scale;
            out->w = 0.0f;
            return out;
        }
    }

    out->x = q->x;
    out->y = q->y;
    out->z = q->z;
    out->w = 0.0f;
    return out;
}
