#include "game.h"

/* Starts anim on the node's motion controller at time, then advances the node to time. A NULL anim only clears
 * the controller's motion. */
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
        *(u32 *)((u8 *)ctrl + 0x5c) = 0;
        return 0;
    }
    if (*(u32 *)((u8 *)ctrl + 0x5c) == 0 && ANIM_CTRL_START_TIME(ctrl) == 0) {
        Lib_AnimCtrlInit(ctrl, anim, time);
    } else {
        Lib_AnimCtrlChangeMotion(ctrl, anim, time);
    }
    return Anim_Advance(node, time);
}
