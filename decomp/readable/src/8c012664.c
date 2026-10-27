#include "game.h"

/* Pitch and yaw that aim along dir. The frame rows are the x, y and z axes: pitch is the elevation above the
 * xy plane, yaw is the heading in that plane. */
void CamAngles_FromDir(s32 *out_pitch, s32 *out_yaw, const Vec3 *dir, const Mat3 *frame)
{
    Vec2 angle_dir;
    f32 comp_x;
    f32 comp_y;
    f32 comp_z;
    f32 horiz_len;

    comp_x = Vec3_Dot(dir, &frame->row[0]);
    comp_z = Vec3_Dot(dir, &frame->row[2]);
    comp_y = Vec3_Dot(dir, &frame->row[1]);

    horiz_len = sh4_fsqrt_rm(sh4_fmac(comp_x, comp_x, comp_y * comp_y));

    angle_dir.x = -comp_z;
    angle_dir.y = horiz_len;
    *out_pitch = Math_Vec2ToAngle(&angle_dir);

    angle_dir.x = -comp_x;
    angle_dir.y = comp_y;
    *out_yaw = Math_Vec2ToAngle(&angle_dir);
}
