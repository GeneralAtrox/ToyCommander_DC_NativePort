#include "game.h"

/* Stops CDDA playback if it was enabled, then clears the track count and the enabled flag. */
void Cdda_Shutdown(void)
{
    if (g_cdda.enabled == 0) {
        return;
    }

    Cdda_Stop();
    g_cdda.track_count = 0;
    g_cdda.enabled = 0;
}
