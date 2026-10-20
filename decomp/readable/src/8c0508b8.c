#include "game.h"

/* Switches a mesh node's animation controller to a new motion and blend motion. With no motion, it clears the
 * controller's motion pointers instead. Then the node advances by time. */
u32 Anim_ChangeBlend(MeshNode *node, void *anim, void *blend, u32 time)
{
    LibAnimCtrl *ctrl;

    if (node == NULL) {
        return 0;
    }
    ctrl = (LibAnimCtrl *)node->data_38;
    if (ctrl == NULL) {
        return 0;
    }

    if (anim == NULL) {
        if (blend == NULL) {
            ctrl->motion = NULL;
            ctrl->blend_motion = NULL;
        }
        return 0;
    }
    if (blend == NULL) {
        return 0;
    }

    if ((ctrl->motion == NULL || ctrl->blend_motion == NULL) && ctrl->start_time == 0) {
        Lib_AnimCtrlInitBlend(ctrl, anim, blend, time);
    } else {
        Lib_AnimCtrlChangeMotionBlend(ctrl, anim, blend, time);
    }

    return Anim_Advance(node, time);
}
