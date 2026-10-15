#include "game.h"

/* Clears the state of one sound channel so its port is closed and nothing is playing. */
void SoundChan_Reset(s32 chan)
{
    SoundChannel *channel = &g_soundChannels[chan];

    Mem_Zero(channel, 0x24u);
}
