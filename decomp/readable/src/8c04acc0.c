#include "game.h"

/* The AICA channel a sound handle is live on, or -1 when the handle is none or no longer live. */
s32 SoundHandle_GetChannel(u32 handle)
{
    u32 channel;

    if (handle == SOUND_HANDLE_NONE) {
        return -1;
    }
    channel = SOUND_HANDLE_CHANNEL(handle);
    if (g_soundChanHandles[channel] == handle) {
        return (s32)channel;
    }
    return -1;
}
