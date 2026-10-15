#include "game.h"

/* Empties the sound sample cache and resets its byte count. */
void SoundSample_ClearCache(void)
{
    LibCache *cache = &g_soundSampleCache;

    Lib_CacheClear(cache);
    g_soundSampleBytes = 0;
}
