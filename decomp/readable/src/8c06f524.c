#include "game.h"

/* Starts a new motion: the frame being blended becomes the one left, and the motion's first key frame is read
 * into the frame being approached. */
void Lib_AnimCtrlChangeMotion(LibAnimCtrl *ctrl, void *motion, u32 startTime)
{
    AnimFile *anim = motion;
    LibAnimPoseBuf *old_from = ctrl->from;
    u32 next_index;

    ctrl->joint_count = anim->node_count;
    ctrl->joint_max = anim->node_count;

    ctrl->from = ctrl->out;
    ctrl->out = old_from;
    ctrl->start_time = startTime;
    ctrl->phase = 0.0f;
    ctrl->motion = anim;

    next_index = Anim_ReadFrame(anim, 0, (AnimFrame *)ctrl->to);
    ctrl->next_frame = next_index;
    ctrl->frame = 0;
    ctrl->frame_duration = ctrl->to->duration;
    ctrl->flags = 0;
}
