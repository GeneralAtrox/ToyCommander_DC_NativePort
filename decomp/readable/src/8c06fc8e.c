#include "game.h"

/* Resets the output pose to the joint count, then adds every key frame whose weight is nonzero. */
void Lib_PoseMixerEvaluate(LibPoseMixer *mixer)
{
    JointPose *output = LIB_POSE_MIXER_POSE(mixer);
    u32 i;
    f32 weight;

    JointPoses_Reset((s32)mixer->joint_count, output);

    for (i = 0u; i < mixer->pose_count; i++) {
        weight = mixer->weights[i];
        if (weight != 0.0f) {
            JointPoses_AddScaled(mixer->joint_count, output, LIB_POSE_MIXER_POSES(mixer, i), weight);
        }
    }
}
