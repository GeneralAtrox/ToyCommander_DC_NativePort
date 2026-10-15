#include "game.h"

/* Sets the sample rate of a sound channel: both the base rate and the rate sent to the driver. */
void SoundChan_SetRate(s32 chan, u32 rate)
{
    SoundChannel *channel = &g_soundChannels[chan];

    channel->base_rate = rate;
    channel->rate = rate;
}
