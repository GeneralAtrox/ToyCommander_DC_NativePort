#include "game.h"

/* Starts the blend from the node's current motion to a new one (or changes the motion when one is already
 * running), then advances the node's animation by time. A null anim and blend clear the two motion words. */
u32 Anim_ChangeBlend(MeshNode *node, void *anim, void *blend, u32 time)
{
    LibAnimCtrl *ctrl;
    u32 motion_word;
    u32 blend_word;

    if (node == NULL) {
        return 0;
    }
    ctrl = (LibAnimCtrl *)node->data_38;
    if (ctrl == NULL) {
        return 0;
    }

    if (anim == NULL) {
        if (blend == NULL) {
            *(u32 *)((u8 *)ctrl + 0x5c) = 0;
            *(u32 *)((u8 *)ctrl + 0x930) = 0;
        }
        return 0;
    }
    if (blend == NULL) {
        return 0;
    }

    motion_word = *(u32 *)((u8 *)ctrl + 0x5c);
    blend_word = *(u32 *)((u8 *)ctrl + 0x930);
    if ((motion_word == 0 || blend_word == 0) && ANIM_CTRL_START_TIME(ctrl) == 0) {
        Lib_AnimCtrlInitBlend(ctrl, anim, blend, time);
    } else {
        Lib_AnimCtrlChangeMotionBlend(ctrl, anim, blend, time);
    }

    return Anim_Advance(node, time);
}
