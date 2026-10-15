#include "game.h"

/* Stops CD audio playback and clears the audio track count. */
void Cdda_Reset(void)
{
    Cdda_Stop();
    g_cdda.track_count = 0;
}
