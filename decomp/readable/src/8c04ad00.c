#include "game.h"

/* Releases the sound channel bound to a handle and marks its slot free. */
void SoundHandle_Free(u32 handle)
{
    s32 chan;

    chan = SoundHandle_GetChannel(handle);
    if (chan == -1) {
        return;
    }

    SoundChan_Clear(chan);
    g_soundChanHandles[chan] = 0xffffffffu;
}
