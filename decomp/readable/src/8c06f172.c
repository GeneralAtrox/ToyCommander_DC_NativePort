#include "game.h"

/* Resets a motion controller and its three frame buffers. With a motion it starts playing that motion; without
 * one it sets the default joint count and clears the poses of the buffers. */
void Lib_AnimCtrlInit(LibAnimCtrl *ctrl, void *motion, u32 startTime)
{
    ctrl->blend_weight = 1.0f;
    ctrl->phase = 0.0f;
    ctrl->start_time = 0;
    ctrl->flags = 0;
    ctrl->from = &ctrl->bufs[0];
    ctrl->out = &ctrl->bufs[1];
    ctrl->to = &ctrl->bufs[2];

    if (motion != 0) {
        Lib_AnimCtrlSetMotion(ctrl, motion, startTime);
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
