#include "game.h"

/* Sets a sound channel's pan from 0..127 (clamped), stored as 0..31. In mono the sent pan is centred on
 * SOUND_CHAN_PAN_MONO whatever was asked. */
void SoundChan_SetPan(s32 chan, s32 pan)
{
    s32 clamped;
    u8 level;
    SoundChannel *channel;

    if (pan < 0) {
        clamped = 0;
    } else if (pan > SOUND_VOLUME_MAX) {
        clamped = SOUND_VOLUME_MAX;
    } else {
        clamped = pan;
    }
    level = (u8)(clamped >> 2);

    channel = &g_soundChannels[chan];
    channel->pan_wanted = level;
    if (g_soundMono == 0) {
        channel->pan = (s8)level;
    } else {
        channel->pan = SOUND_CHAN_PAN_MONO;
    }
}
