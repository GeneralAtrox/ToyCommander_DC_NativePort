#include "game.h"

/* Starts each of the count aim nodes at speed 0 from angle 0 to angle 0; returns the node after the last. */
AimNode *UnitSlots_InitGunPitch(AimNode *nodes, s32 count)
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
