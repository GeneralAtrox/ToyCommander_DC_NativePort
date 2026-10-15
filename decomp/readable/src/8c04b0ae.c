#include "game.h"

/* Returns the cached SoundDef for name (loaded on first use), or 0 for a null or empty name. */
SoundDef *SoundDef_Acquire(const char *name)
{
    u32 entry;

    if (name == 0) {
        return 0;
    }
    if (name[0] == '\0') {
        return 0;
    }
    entry = (u32)Lib_CacheAcquire(&g_soundDefCache, (u32)(uintptr_t)name, 0);
    return (SoundDef *)(uintptr_t)entry;
}
