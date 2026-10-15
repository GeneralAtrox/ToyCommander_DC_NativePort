#include "game.h"

/* Looks up the name of a sound definition in the sound definition cache. */
const char *SoundDef_GetName(const SoundDef *def)
{
    return (const char *)Lib_CacheGetKey(&g_soundDefCache, (s32)(uintptr_t)def);
}
