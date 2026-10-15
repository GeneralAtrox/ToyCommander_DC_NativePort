#include "game.h"

/* Blends the whole-model pose (index 0), then joint_count joint poses (indices 1..joint_count) from a
 * and b into out with weight_a. */
void JointPoses_Blend(u32 joint_count, JointPose *out, const JointPose *a, const JointPose *b, f32 weight_a)
{
    u32 i;

    JointPose_Blend(out, a, b, weight_a);
    for (i = 0; i < joint_count; i++) {
        JointPose_Blend(out + i + 1, a + i + 1, b + i + 1, weight_a);
    }
}
