#include "game.h"

/* Returns the first channel that is not taken. If every channel is taken, returns the one-shot channel set up
 * longest ago (smallest serial), or -1 when none is one-shot. */
s32 SoundChan_Alloc(void)
{
    u32 oldest_age = 0;
    s32 oldest = -1;
    s32 chan;

    for (chan = 0; chan < SOUND_CHANNEL_COUNT; chan++) {
        SoundChannel *sc = &g_soundChannels[chan];
        u32 age;

        if (g_soundChanBusy[chan] == 0) {
            return chan;
        }
        if (sc->oneshot != 0) {
            age = g_soundChanSerial - sc->serial;
            if (age > oldest_age) {
                oldest = chan;
                oldest_age = age;
            }
        }
    }
    return oldest;
}
