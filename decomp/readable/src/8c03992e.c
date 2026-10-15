#include "game.h"

/* Starts each of the first count nodes with zero speed and zero from/to angles.
 * Returns the node after the last one started (nodes itself when count <= 0). */
AimNode *UnitSlots_InitSpin(AimNode *nodes, s32 count)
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
