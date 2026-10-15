#include "game.h"

/* Attaches a motion controller to a mesh node and starts its blend. The node is only updated when both the
 * animation and the blend motion are given; returns 0 when nothing was started. */
u32 Anim_StartBlend(MeshNode *node, LibAnimCtrl *ctrl, void *anim, void *blend, u32 time)
{
    if (node == NULL || ctrl == NULL) {
        return 0;
    }

    node->data_38 = (u8 *)ctrl;
    Lib_AnimCtrlInitBlend(ctrl, anim, blend, time);

    if (anim != NULL && blend != NULL) {
        Anim_Advance(node, time);
    }

    return 1;
}
