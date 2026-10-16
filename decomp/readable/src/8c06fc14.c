#include "game.h"

/* Clears the mixer, takes the joint counts and frame count from the motion, and copies each frame's pose
 * into the mixer. The frame count is capped at LIB_POSE_MIXER_MAX_POSES, but the copy loop runs over the
 * motion's block count. */
void Lib_PoseMixerInit(LibPoseMixer *mixer, void *motion)
{
    AnimFile *anim = (AnimFile *)motion;
    LibAnimPoseBuf frame;
    u32 i;

    Mem_Zero(mixer, LIB_POSE_MIXER_SIZE);
    mixer->joint_count = anim->node_count;
    mixer->joint_max = anim->node_count;
    mixer->pose_count = anim->block_count;
    if (mixer->pose_count > LIB_POSE_MIXER_MAX_POSES) {
        mixer->pose_count = LIB_POSE_MIXER_MAX_POSES;
    }

    for (i = 0; i < anim->block_count; i++) {
        Anim_ReadFrame(anim, i, (AnimFrame *)&frame);
        Shc_BlockCopy((u32)sizeof(mixer->poses[0]), mixer->poses[i], (u8 *)&frame + sizeof(AnimFrame));
    }
}
