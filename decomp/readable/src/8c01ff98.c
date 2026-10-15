#include "game.h"

/* Drops the aim target: both axes are set to hold their current angle, with no turn speed. */
void AimJoint_ClearTarget(AimJoint *joint)
{
    joint->flags &= ~AIM_HAS_TARGET;
    joint->target = NULL;
    AimNode_SetTarget(&joint->pitch.node, 0, (u32)joint->pitch.node.current);
    AimNode_SetTarget(&joint->yaw.node, 0, (u32)joint->yaw.node.current);
}
