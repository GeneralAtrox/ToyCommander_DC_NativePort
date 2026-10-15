#include "game.h"

/* Sets the volume of a sound handle's channel, clamped to 0..0x7f. Returns the volume applied, or -1 when the
 * handle has no channel. */
s32 SoundHandle_SetVolume(u32 handle, s32 volume)
{
    s32 channel;
    s32 clamped;

    channel = SoundHandle_GetChannel(handle);
    if (channel == -1) {
        return -1;
    }

    clamped = volume;
    if (clamped < 0) {
        clamped = 0;
    } else if (clamped > 0x7f) {
        clamped = 0x7f;
    }

    SoundChan_SetVolume(channel, clamped);
    return clamped;
}
