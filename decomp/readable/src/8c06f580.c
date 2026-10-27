#include "game.h"

/* A word as an unsigned integer, converted to f32 (the original converts it as signed, then adds 2^32). */
static f32 WordToFloat(u32 word)
{
    f32 value = (f32)(s32)word;

    if ((s32)word < 0) {
        value = value + 4294967296.0f;
    }
    return value;
}

/* Starts a blend from the current pose to two motions: the frame being left becomes the output, both motions
 * read their first frame, and the blended duration and pose are set from blend_weight. */
void Lib_AnimCtrlChangeMotionBlend(LibAnimCtrl *ctrl, void *motion, void *blendMotion, u32 startTime)
{
    LibAnimPoseBuf motionFrame;
    LibAnimPoseBuf blendFrame;
    u32 motionJoints;
    u32 blendJoints;
    u32 jointCount;
    LibAnimPoseBuf *previous;
    f32 motionDuration;
    f32 blendDuration;
    f32 duration;

    blendJoints = ((AnimFile *)blendMotion)->node_count;
    motionJoints = ((AnimFile *)motion)->node_count;
    if (motionJoints < blendJoints) {
        jointCount = motionJoints;
    } else {
        jointCount = blendJoints;
    }
    ctrl->joint_count = jointCount;
    ctrl->joint_max = jointCount;

    previous = ctrl->from;
    ctrl->from = ctrl->out;
    ctrl->out = previous;
    ctrl->phase = 0.0f;
    ctrl->start_time = startTime;
    ctrl->motion = (AnimFile *)motion;
    ctrl->blend_motion = (AnimFile *)blendMotion;
    ctrl->frame = 0;
    ctrl->flags = 0;

    ctrl->next_frame = Anim_ReadFrame(ctrl->motion, 0, (AnimFrame *)&motionFrame);
    (void)Anim_ReadFrame(ctrl->blend_motion, 0, (AnimFrame *)&blendFrame);

    motionDuration = WordToFloat(motionFrame.duration);
    blendDuration = WordToFloat(blendFrame.duration);
    duration = sh4_fmac(motionDuration, ctrl->blend_weight, (1.0f - ctrl->blend_weight) * blendDuration);
    if (duration > 2147483648.0f) {
        duration = duration - 4294967296.0f;
    }
    ctrl->frame_duration = (u32)sh4_ftrc(duration);

    JointPoses_Blend(ctrl->motion->node_count,
                     LIB_ANIM_POSE_BUF_JOINTS(ctrl->to),
                     LIB_ANIM_POSE_BUF_JOINTS(&motionFrame),
                     LIB_ANIM_POSE_BUF_JOINTS(&blendFrame),
                     ctrl->blend_weight);

    ctrl->flags |= motionFrame.flags | blendFrame.flags;
}
