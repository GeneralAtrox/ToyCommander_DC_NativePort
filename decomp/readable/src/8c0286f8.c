#include "game.h"

/* Starts the animation on the node's controller. */
u32 Menu_StartAnim(MeshNode *node, LibAnimCtrl *ctrl, void *anim, u32 time)
{
    return Anim_Start(node, ctrl, anim, time);
}
