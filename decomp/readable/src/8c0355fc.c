#include "game.h"

/* Clears the 31 joint poses and sets the scale of each to 1. */
void JointPoses_ResetMax(JointPose *poses)
{
    const s32 poseCount = 31;
    s32 index;

    Mem_Zero(poses, (u32)(poseCount * sizeof(JointPose)));
    for (index = 0; index < poseCount; index++) {
        poses[index].scale = 1.0f;
    }
}
