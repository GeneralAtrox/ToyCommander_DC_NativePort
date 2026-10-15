#include "game.h"

/* Makes motion the controller's motion, clears its blend, takes the motion's joint count and starts it at frame 0. */
void Lib_AnimCtrlSetMotion(LibAnimCtrl *ctrl, void *motion, u32 startTime)
{
    AnimFile *anim = (AnimFile *)motion;

    ctrl->motion = anim;
    ctrl->blend_motion = 0;
    ctrl->joint_count = anim->node_count;
    ctrl->joint_max = anim->node_count;

    Lib_AnimCtrlSetFrame(ctrl, 0, startTime);
}
