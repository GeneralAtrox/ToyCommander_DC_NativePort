#include "game.h"

/* Resets CD audio and rescans the disc. Once enabled, it only reports the known track count. */
s32 Cdda_Init(void)
{
    if (g_cdda.enabled != 0) {
        return g_cdda.track_count;
    }
    Cdda_Stop();
    g_cdda.track_count = 0;
    Cdda_SetVolume(0x7f);
    g_cdda.enabled = 1;
    return Cdda_ScanTracks();
}
