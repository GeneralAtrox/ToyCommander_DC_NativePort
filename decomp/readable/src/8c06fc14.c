#include "game.h"

/* Clears a pose mixer and fills it from a motion: its joint and pose counts, then one pose per key frame,
 * copied from the frame's pose block. */
void Lib_PoseMixerInit(LibPoseMixer *mixer, void *motion)
{
    AnimFile *anim = motion;
    AnimFrame frame;
    u32 i;

    Mem_Zero(mixer, LIB_POSE_MIXER_SIZE);

    mixer->joint_count = anim->node_count;
    mixer->joint_max = anim->node_count;
    mixer->pose_count = anim->block_count;
    if (mixer->pose_count > LIB_POSE_MIXER_MAX_POSES) {
        mixer->pose_count = LIB_POSE_MIXER_MAX_POSES;
    }

    for (i = 0; i < anim->block_count; i++) {
        Anim_ReadFrame(anim, i, &frame);
        Shc_BlockCopy((u32)sizeof(mixer->poses[0]), mixer->poses[i],
                      (u8 *)&frame + sizeof(AnimFrame));
    }
}
