#include "game.h"

/* Pushes the current game time and frame length onto g_clockStack. */
void Clock_Save(void)
{
    ClockState saved;
    u32 *words = (u32 *)&saved;

    words[0] = g_gameTime;
    words[1] = g_frameTicks;
    (void)Lib_DynArrayPush((LibDynArray *)g_clockStack, &saved);
}
