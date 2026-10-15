#include "game.h"

/* Scales a 16-bit joint angle by weight, truncating towards zero. */
static s16 scale_angle(s16 angle, f32 weight)
{
    return (s16)sh4_ftrc(weight * (f32)angle);
}

/* Applies a joint pose to xf with its translation and angles scaled by weight.
 * A weight of 1 is the plain pose. */
void Lib_TransformApplyPoseScaled(Transform *xf, const JointPose *pose, f32 weight)
{
    Transform scaled;
    s16 angle_x;
    s16 angle_y;
    s16 angle_z;

    if (weight == 1.0f) {
        Lib_TransformApplyPose(xf, pose);
        return;
    }

    scaled.pos.x = pose->pos.x * weight;
    scaled.pos.y = pose->pos.y * weight;
    scaled.pos.z = pose->pos.z * weight;

    angle_x = scale_angle(pose->rot_x, weight);
    angle_y = scale_angle(pose->rot_y, weight);
    angle_z = scale_angle(pose->rot_z, weight);

    Mat3_FromEuler(&scaled.rot, angle_x, angle_y, angle_z);
    Transform_Mul(xf, xf, &scaled);
}
