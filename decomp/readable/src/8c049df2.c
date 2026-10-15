#include "game.h"

/* Returns the CD audio track the game last asked for (not the one the drive is playing). */
s32 Cdda_GetRequest(void)
{
    return g_cdda.request.id;
}
