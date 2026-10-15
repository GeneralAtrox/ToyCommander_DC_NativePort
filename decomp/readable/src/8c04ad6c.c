#include "game.h"

/* Sets the pitch of the channel playing this handle. Returns -1.0f when the
   handle has no channel, otherwise returns the requested pitch. */
f32 SoundHandle_SetPitch(u32 handle, f32 pitch)
{
    s32 channel = SoundHandle_GetChannel(handle);

    if (channel == -1) {
        return -1.0f;
    }

    SoundChan_SetPitch(channel, pitch);
    return pitch;
}
