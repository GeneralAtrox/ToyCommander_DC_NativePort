#include "game.h"

/* Returns the sample rate stored in a decoded sound sample. */
s32 SoundSample_GetRate(const LibSoundSample *sample)
{
    return sample->sampleRate;
}
