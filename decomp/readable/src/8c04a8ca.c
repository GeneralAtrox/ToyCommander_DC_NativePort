#include "game.h"

/* Sets g_soundMono from the system config and sets the pan of every AICA channel: mono puts all of them in the
 * centre, stereo uses each channel's wanted pan. Then it sends the CD pan. */
void Sound_ApplyStereo(void)
{
    u32 mono;
    u32 i;
    SoundChannel *channel;
    u32 left;
    u32 right;

    mono = (g_sysConfigFlags & 1u) == 0;
    g_soundMono = mono;

    for (i = 0; i < SOUND_CHANNEL_COUNT; i++) {
        channel = &g_soundChannels[i];
        if (mono) {
            channel->pan = SOUND_CHAN_PAN_MONO;
        } else {
            channel->pan = (s8)channel->pan_wanted;
        }
    }

    if (mono) {
        left = 0x40;
        right = 0x40;
    } else {
        left = 0;
        right = 0x7f;
    }
    acCdSetPan(left, right);
}
