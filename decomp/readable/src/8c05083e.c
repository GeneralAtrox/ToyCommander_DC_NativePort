#include "game.h"

/* Switches a mesh node's animation to anim (starting it, or changing motion if one is already playing),
 * then advances the node by time. A NULL anim just detaches the motion. */
u32 Anim_Change(MeshNode *node, void *anim, u32 time)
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
        ctrl->motion = NULL;
        return 0;
    }
    if (ctrl->motion == NULL && ctrl->start_time == 0) {
        Lib_AnimCtrlInit(ctrl, anim, time);
    } else {
        Lib_AnimCtrlChangeMotion(ctrl, anim, time);
    }
    return Anim_Advance(node, time);
}
