#include "game.h"

/* Stops CD audio: retries the SDK stop while the drive is busy, then clears the track state. */
void Cdda_Stop(void)
{
    s32 result;

    do {
        result = Gd_DaStop();
    } while (result == CDDA_SDK_BUSY);

    g_cdda.request.id = CDDA_NO_TRACK;
    g_cdda.current.id = CDDA_NO_TRACK;
    g_cdda.request.paused = 0;
    g_cdda.current.paused = 0;
}
