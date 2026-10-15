#include "game.h"

/* Clears the pose block, then sets the scale of the whole-model pose (poses[0]) and of each of the joint_count
 * joint poses after it to 1. */
void JointPoses_Reset(s32 joint_count, JointPose *poses)
{
    u32 i;

    (void)Mem_Zero(poses, 0x2e8);
    poses[0].scale = 1.0f;
    for (i = 0; i < (u32)joint_count; i++) {
        poses[i + 1].scale = 1.0f;
    }
}
