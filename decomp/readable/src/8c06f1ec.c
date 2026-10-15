#include "game.h"

/* Starts a blended playback. The three pose buffers (from, out, to) are laid out in the controller;
 * with both motions given the work is handed to Lib_AnimCtrlSetMotionBlend, otherwise the buffers
 * are reset to the default joint count. */
void Lib_AnimCtrlInitBlend(LibAnimCtrl *ctrl, void *motion, void *blendMotion, u32 startTime)
{
    ctrl->blend_weight = 1.0f;
    ctrl->phase = 0.0f;
    ctrl->start_time = 0;
    ctrl->flags = 0;
    ctrl->from = &ctrl->bufs[0];
    ctrl->out = &ctrl->bufs[1];
    ctrl->to = &ctrl->bufs[2];

    if (motion != 0 && blendMotion != 0) {
        Lib_AnimCtrlSetMotionBlend(ctrl, motion, blendMotion, startTime);
        return;
    }

    ctrl->joint_count = LIB_ANIM_DEFAULT_JOINTS;
    ctrl->joint_max = LIB_ANIM_DEFAULT_JOINTS;
    ctrl->out->duration = 0;
    ctrl->out->flags = 0;

    JointPoses_Reset(LIB_ANIM_DEFAULT_JOINTS, LIB_ANIM_POSE_BUF_JOINTS(ctrl->from));
    JointPoses_Reset(LIB_ANIM_DEFAULT_JOINTS, LIB_ANIM_POSE_BUF_JOINTS(ctrl->out));
    JointPoses_Reset(LIB_ANIM_DEFAULT_JOINTS, LIB_ANIM_POSE_BUF_JOINTS(ctrl->to));
}
