#include "game.h"

/* Takes channel chan for a sample: gives it a new serial, copies the sample's format and rate, and opens it
 * without playing. The pan and volume are left as they were. */
void SoundChan_Setup(s32 chan, const LibSoundSample *sample)
{
    SoundChannel *channel = &g_soundChannels[chan];
    u32 serial = g_soundChanSerial;

    channel->serial = serial;
    g_soundChanSerial = serial + 1u;
    if (g_soundChanSerial == 0u) {
        g_soundChanSerial = 1u;
    }

    g_soundChanBusy[chan] = 0xffu;

    channel->data = sample->data;
    channel->size = sample->dataBytes;
    channel->format = sample->format;
    channel->base_rate = (u32)sample->sampleRate;
    channel->rate = (u32)sample->sampleRate;
    channel->pitch = 0.0f;
    channel->link = 0u;
    channel->open = 1u;
    channel->play = 0u;
}
