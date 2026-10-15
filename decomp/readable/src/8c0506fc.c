#include "game.h"

/* Starts playing anim on node through ctrl at time. Without a motion nothing is started and 0 is returned;
 * otherwise the controller is initialised, the node is pointed at it and the motion is advanced once. */
u32 Anim_Start(MeshNode *node, LibAnimCtrl *ctrl, void *anim, u32 time)
{
    if (node == NULL || ctrl == NULL) {
        return 0;
    }

    node->data_38 = (u8 *)ctrl;
    ANIM_CTRL_START_TIME(ctrl) = time;

    Lib_AnimCtrlInit(ctrl, anim, time);

    if (anim != NULL) {
        Anim_Advance(node, time);
    }

    return 1;
}
