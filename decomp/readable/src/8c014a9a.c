#include "game.h"

/* Starts an aim node turning from angle from toward angle to. The turn speed comes from Angle_TurnSpeed; the
 * node's rate counter starts at RATE_ACCUM_START and is stamped with the current game time. */
void AimNode_Start(AimNode *node, s32 speed, u32 from, u32 to)
{
    s32 turn_speed;

    turn_speed = Angle_TurnSpeed(speed, from, to);
    node->rate.rate = turn_speed;
    node->rate.accum = RATE_ACCUM_START;
    node->rate.last_time = g_gameTime;
    node->current = (u16)from;
    node->target = (u16)to;
}
