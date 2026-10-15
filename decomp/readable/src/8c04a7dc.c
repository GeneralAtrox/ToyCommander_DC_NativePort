#include "game.h"

/* Sets the pitch (semitones) of sound channel chan. The driver turns it into a rate. */
void SoundChan_SetPitch(s32 chan, f32 pitch)
{
    SoundChannel *channel = &g_soundChannels[chan];

    channel->pitch = pitch;
}
