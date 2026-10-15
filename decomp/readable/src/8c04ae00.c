#include "game.h"

/* Returns the current read position of the sound handle's channel, or 0 if the handle has no channel. */
u32 SoundHandle_GetPosition(u32 handle)
{
    s32 channel;
    u32 position;

    channel = SoundHandle_GetChannel(handle);
    if (channel == -1) {
        return 0;
    }

    position = 0;
    (void)acDigiGetCurrentReadPosition((u32)channel, &position);
    return position;
}
