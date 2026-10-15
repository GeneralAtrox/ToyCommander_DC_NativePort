#include "game.h"

/* Quaternion for a rotation of `angle` about `axis`. The angle is in fsca units (65536 per turn), and the
 * quaternion uses half of it.
 */
Quat *Quat_FromAxisAngle(Quat *out, const Vec3 *axis, s32 angle)
{
    u32 half_angle;
    f32 sin_half;
    f32 cos_half;
    f32 x;
    f32 y;
    f32 z;

    half_angle = (u32)(angle >> 1);
    sh4_fsca(half_angle, &sin_half, &cos_half);
    out->w = cos_half;
    x = axis->x;
    y = axis->y;
    z = axis->z;
    out->z = z * sin_half;
    out->y = y * sin_half;
    out->x = x * sin_half;
    return out;
}
