#include "game.h"

/* Runs the sound channel pass: after the common sound update, every live channel whose
 * SoundChan_IsBusy check reports it free has its handle released. */
void SoundChan_Update(void)
{
    u32 chan;

    SoundChan_SyncPorts();
    for (chan = 0; chan < SOUND_CHANNEL_COUNT; chan++) {
        u32 handle = g_soundChanHandles[chan];

        if (handle == SOUND_HANDLE_NONE) {
            continue;
        }
        if (SoundChan_IsBusy((s32)chan) == 0) {
            SoundHandle_Free(handle);
        }
    }
}
