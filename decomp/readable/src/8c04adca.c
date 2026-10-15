#include "game.h"

/* Sets the pan of a sound handle's channel. The pan is clamped to 0..127; returns the clamped pan,
 * or -1 when the handle has no channel. */
s32 SoundHandle_SetPan(u32 handle, s32 pan)
{
    s32 chan;
    s32 clamped;

    chan = SoundHandle_GetChannel(handle);
    if (chan == -1) {
        return -1;
    }

    clamped = pan;
    if (clamped < 0) {
        clamped = 0;
    } else if (clamped > 0x7f) {
        clamped = 0x7f;
    }

    SoundChan_SetPan(chan, clamped);
    return clamped;
}
