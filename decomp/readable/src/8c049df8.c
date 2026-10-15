#include "game.h"

/* Returns the number of audio tracks found by Cdda_ScanTracks. */
s32 Cdda_GetTrackCount(void)
{
    return g_cdda.track_count;
}
