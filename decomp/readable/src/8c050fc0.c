#include "game.h"

/* Clears the pose to the identity: zero position, zero rotation, unit scale. */
void JointPose_Reset(JointPose *pose)
{
    Mem_Zero(&pose->rot_x, 8);
    Mem_Zero(pose, 0xc);
    pose->scale = 1.0f;
}
