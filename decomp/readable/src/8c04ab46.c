#include "game.h"

/* Drops one reference to a sample's cache entry; a NULL sample is ignored. */
void SoundSample_Release(LibSoundSample *sample)
{
    if (sample == NULL) {
        return;
    }
    Lib_CacheRelease(&g_soundSampleCache, (s32)(uintptr_t)sample);
}
