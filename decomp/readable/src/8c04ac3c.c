#include "game.h"

/* Opens channel chan on sample: the channel gets the next handle (sequence << 8 | chan), is set up with
 * SoundChan_Setup, and its handle is recorded in g_soundChanHandles. Returns the handle. */
u32 SoundChan_Open(s32 chan, const LibSoundSample *sample)
{
    u32 handle;

    handle = g_soundChanHandleSeq | (u32)chan;
    g_soundChanHandleSeq += SOUND_HANDLE_SEQ_STEP;
    SoundChan_Setup(chan, sample);
    g_soundChanHandles[chan] = handle;
    return handle;
}
