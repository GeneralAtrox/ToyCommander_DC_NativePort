#include "game.h"

/* Combines xf with the joint pose: the pose's Euler rotation and position form a local transform, and xf becomes
 * xf * local. */
void Lib_TransformApplyPose(Transform *xf, const JointPose *pose)
{
    Transform local;

    Mat3_FromEuler(&local.rot, pose->rot_x, pose->rot_y, pose->rot_z);
    local.pos = pose->pos;
    Transform_Mul(xf, xf, &local);
}
