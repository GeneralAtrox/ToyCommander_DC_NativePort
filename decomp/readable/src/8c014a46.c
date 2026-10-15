#include "game.h"

/* Starts a rate counter turning from one angle to another at the given speed. The counter's fraction is
 * set to half a unit so the first take rounds to nearest, and the time is now. */
void RateCounter_StartTurn(RateCounter *rc, s32 speed, u32 from, u32 to)
{
    rc->rate = Angle_TurnSpeed(speed, from, to);
    rc->accum = RATE_ACCUM_START;
    rc->last_time = g_gameTime;
}
