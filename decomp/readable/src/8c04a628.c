#include "game.h"

/* Returns 1 if the sound channel is marked busy, 0 otherwise. */
u32 SoundChan_IsBusy(s32 chan)
{
    u8 busy;

    busy = g_soundChanBusy[chan];
    if (busy != 0) {
        return 1;
    }
    return 0;
}
