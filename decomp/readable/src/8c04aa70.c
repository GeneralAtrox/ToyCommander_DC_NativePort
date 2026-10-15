#include "game.h"

/* Loads a sample file into a new LibSoundSample. On success returns it, stores its data size in *size_out (if given)
 * and adds it to g_soundSampleBytes. On failure frees the block and returns 0. */
LibSoundSample *SoundSample_Load(const char *name, u32 *size_out)
{
    /* LibSoundSample is 0x18 bytes on the SH4 target. */
    LibSoundSample *sample;

    sample = (LibSoundSample *)Mem_AllocAligned(0x18);
    if (sample == 0) {
        return 0;
    }
    Mem_Zero(sample, 0x18);

    if (SoundSample_LoadFile(sample, name) == 0) {
        Mem_FreeAligned(sample);
        return 0;
    }
    if (size_out != 0) {
        *size_out = sample->dataBytes;
    }
    g_soundSampleBytes += sample->dataBytes;
    return sample;
}
