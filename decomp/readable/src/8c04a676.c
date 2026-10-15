#include "game.h"

/* Clears the wanted state of every AICA sound channel. */
void SoundChan_ResetAll(void)
{
    s32 chan;

    for (chan = 0; chan < SOUND_CHANNEL_COUNT; chan++) {
        (void)Mem_Zero(&g_soundChannels[chan], 0x24u);
    }
}
