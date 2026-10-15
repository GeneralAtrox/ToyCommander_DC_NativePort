#include "game.h"

/* Restarts a meter's animation: half a unit accumulated, starts counting from the current game time at the given rate. */
void MeterAnim_Restart(MeterAnim *m, s32 rate)
{
    m->accum = 500;
    m->last_time = g_gameTime;
    m->rate = rate;
}
