#include "game.h"

/* Starts a sample on a free sound channel and returns its handle, or 0xffffffff if no channel is free. */
u32 Sound_PlaySample(const LibSoundSample *sample, s32 volume, s32 pan, s32 oneshot, f32 pitch)
{
    s32 chan;
    u32 handle;

    chan = SoundChan_Alloc();
    if (chan == -1) {
        return 0xffffffffu;
    }

    handle = SoundChan_Open(chan, sample);
    SoundHandle_SetPitch(handle, pitch);
    SoundHandle_SetPan(handle, pan);
    SoundHandle_SetVolume(handle, volume);
    SoundChan_Start(chan, 0, oneshot);
    return handle;
}
