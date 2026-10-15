#include "game.h"

/* Drops one reference to a sound definition in the sound cache; a NULL def is ignored. */
void SoundDef_Release(SoundDef *def)
{
    if (def == 0) {
        return;
    }

    Lib_CacheRelease(&g_soundDefCache, (s32)(uintptr_t)def);
}
