#include "game.h"

/* Counts the sound channels that currently hold a live handle. */
s32 SoundHandle_CountOpen(void)
{
    s32 count = 0;
    s32 chan;

    for (chan = 0; chan < SOUND_CHANNEL_COUNT; chan++) {
        if (g_soundChanHandles[chan] != SOUND_HANDLE_NONE) {
            count++;
        }
    }
    return count;
}
