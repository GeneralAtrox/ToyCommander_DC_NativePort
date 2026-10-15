#include "game.h"

/* Adds scale times each delta pose to the matching acc pose. Joint 0 is always done first; the loop then
 * runs joint_count times over joints 1..joint_count, as the original does. */
void JointPoses_AddScaled(u32 joint_count, JointPose *acc, const JointPose *delta, f32 scale)
{
    u32 i;

    JointPose_AddScaled(acc, acc, delta, scale);
    for (i = 0; i < joint_count; i++) {
        JointPose_AddScaled(acc + i + 1, acc + i + 1, delta + i + 1, scale);
    }
}
