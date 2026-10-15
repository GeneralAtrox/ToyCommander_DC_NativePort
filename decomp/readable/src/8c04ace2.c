#include "game.h"

// Returns 1 if the sound handle maps to a channel that is still busy, else 0.
u32 SoundHandle_IsPlaying(u32 handle)
{
    s32 chan = SoundHandle_GetChannel(handle);

    if (chan == -1) {
        return 0;
    }
    return SoundChan_IsBusy(chan);
}
