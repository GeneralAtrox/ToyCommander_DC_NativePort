#include "game.h"

/* Stops the sound channel bound to a handle, resets it and frees the handle slot. */
void SoundHandle_Stop(u32 handle)
{
    s32 chan;

    chan = SoundHandle_GetChannel(handle);
    if (chan == -1)
    {
        return;
    }

    SoundChan_Reset(chan);
    SoundChan_Clear(chan);
    g_soundChanHandles[chan] = 0xffffffffu;
}
