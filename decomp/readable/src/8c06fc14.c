#include "game.h"

/* Clears a pose mixer, takes the joint and frame counts from the motion (at most LIB_POSE_MIXER_MAX_POSES
 * frames are kept as the pose count), and copies every key frame's pose into the mixer. */
void Lib_PoseMixerInit(LibPoseMixer *mixer, void *motion)
{
    AnimFile *anim = (AnimFile *)motion;
    u32 frame_index;

    Mem_Zero(mixer, sizeof(LibPoseMixer));
    mixer->joint_count = anim->node_count;
    mixer->joint_max = anim->node_count;
    mixer->pose_count = anim->block_count;
    if (mixer->pose_count > LIB_POSE_MIXER_MAX_POSES) {
        mixer->pose_count = LIB_POSE_MIXER_MAX_POSES;
    }

    for (frame_index = 0; frame_index < anim->block_count; frame_index++) {
        /* Zeroed first so the joints the motion does not fill are copied as 0. */
        LibAnimPoseBuf frame = {0};

        Anim_ReadFrame(anim, frame_index, (AnimFrame *)&frame);
        Shc_BlockCopy(sizeof(frame.poses), mixer->poses[frame_index], frame.poses);
    }
}
