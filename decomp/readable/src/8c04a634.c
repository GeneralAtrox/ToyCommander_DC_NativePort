#include "game.h"

/* Returns 1 when no sound channel is taken (every g_soundChanBusy entry is clear), 0 otherwise. */
u32 SoundChan_AllFree(void)
{
    u32 chan;

    for (chan = 0; chan < SOUND_CHANNEL_COUNT; chan++) {
        if (g_soundChanBusy[chan] != 0) {
            return 0;
        }
    }
    return 1;
}
