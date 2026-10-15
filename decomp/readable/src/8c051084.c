#include "game.h"

/* Blends each joint pose from `from` to `to` by t into `out`. Pose [0] is the root pose and is skipped,
 * so the joints are [1 .. joint_count]. */
void JointPoses_Lerp(u32 joint_count, JointPose *out, const JointPose *from, const JointPose *to, f32 t)
{
    JointPose *out_joint = out + 1;
    const JointPose *from_joint = from + 1;
    const JointPose *to_joint = to + 1;
    u32 i;

    for (i = 0; i < joint_count; i++) {
        JointPose_Lerp(&out_joint[i], &from_joint[i], &to_joint[i], t);
    }
}
