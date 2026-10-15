#include "game.h"

/* Starts blendMotion on ctrl: the controller plays the joints both motions share, from startTime. */
void Lib_AnimCtrlSetMotionBlend(LibAnimCtrl *ctrl, void *motion, void *blendMotion, u32 startTime)
{
    u32 motionJoints;
    u32 blendJoints;
    u32 joints;

    ctrl->motion = motion;
    ctrl->blend_motion = blendMotion;
    motionJoints = ((struct AnimFile *)motion)->node_count;
    blendJoints = ((struct AnimFile *)blendMotion)->node_count;

    joints = motionJoints;
    if (blendJoints < motionJoints) {
        joints = blendJoints;
    }
    ctrl->joint_count = joints;
    ctrl->joint_max = joints;

    Lib_AnimCtrlSetFrame(ctrl, 0u, startTime);
}
