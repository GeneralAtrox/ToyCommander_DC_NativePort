#include "game.h"

/* Starts every steer node in the array at speed 0, from 0 to 0. Returns the node just past the last one. */
AimNode *UnitSlots_InitSteer(AimNode *nodes, s32 count)
{
    AimNode *node = nodes;
    s32 remaining = count;

    while (remaining > 0) {
        AimNode_Start(node, 0, 0, 0);
        node++;
        remaining--;
    }
    return node;
}
