#include "game.h"

/* Aims the node at target: the turn speed toward it is worked out from the current angle, and the
 * target angle is kept as its low 16 bits. */
void AimNode_SetTarget(AimNode *node, s32 speed, u32 target)
{
    s32 turn_speed;

    turn_speed = Angle_TurnSpeed(speed, node->current, target);
    RateCounter_SetRate(&node->rate, turn_speed);
    node->target = target & 0xffffu;
}
