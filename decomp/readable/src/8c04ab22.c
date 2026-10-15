#include "game.h"

/* Returns the cached sample for a non-empty name, loading it on first use.
 * A NULL or empty name gives NULL without touching the cache. */
LibSoundSample *SoundSample_Acquire(const char *name)
{
    u32 entry;

    if (name == NULL) {
        return NULL;
    }
    if (name[0] == '\0') {
        return NULL;
    }
    entry = (u32)Lib_CacheAcquire(&g_soundSampleCache, (u32)(uintptr_t)name, 0u);
    return (LibSoundSample *)(uintptr_t)entry;
}
