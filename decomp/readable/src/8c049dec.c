#include "game.h"

/* Returns the pause flag of the track the game last requested. */
s32 Cdda_IsRequestPaused(void)
{
    return g_cdda.request.paused;
}
