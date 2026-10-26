#include "game.h"

/* Sets out to a yaw rotation between the yaw of from and the yaw of to, t of the way (the yaw of a matrix is
 * the heading of its last row in the XZ plane). */
void Mat3_LerpYaw(Mat3 *out, const Mat3 *from, const Mat3 *to, f32 t)
{
    Vec3 from_flat;
    Vec3 to_flat;
    Vec3 from_dir;
    Vec3 to_dir;
    s32 from_angle;
    s32 to_angle;
    s32 angle_delta;
    s32 yaw;

    from_flat.x = from->row[2].x;
    from_flat.y = 0.0f;
    from_flat.z = from->row[2].z;
    Vec3_Normalize(&from_dir, &from_flat);

    to_flat.x = to->row[2].x;
    to_flat.y = 0.0f;
    to_flat.z = to->row[2].z;
    Vec3_Normalize(&to_dir, &to_flat);

    from_angle = (s32)sh4_ftrc(Math_Acos(from_dir.x) * 10430.378f);
    if (from_dir.z < 0.0f) {
        from_angle = -from_angle;
    }

    to_angle = Math_AcosAngle(to_dir.x);
    if (to_dir.z < 0.0f) {
        to_angle = -to_angle;
    }

    angle_delta = to_angle - from_angle;
    yaw = (s32)sh4_ftrc(sh4_fmac(t, (f32)angle_delta, (f32)from_angle));
    Mat3_SetRotY(out, yaw);
}
