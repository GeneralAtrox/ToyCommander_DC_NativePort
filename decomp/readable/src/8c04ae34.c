#include "game.h"

/* Resets the channel table, then frees the handle of every sound channel. */
void SoundChan_FreeAll(void)
{
    u32 channel;

    SoundChan_ResetAll();
    for (channel = 0; channel < SOUND_CHANNEL_COUNT; channel++) {
        SoundHandle_Free(channel);
    }
}
