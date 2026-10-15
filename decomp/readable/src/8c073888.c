#include "game.h"

/* Releases one reference to the entry for key in the material cache. */
void Lib_ResCacheRelease(u32 key)
{
    u32 keyCopy = key;

    (void)&keyCopy;
    Lib_CacheRelease(&g_libMaterialCache, (s32)key);
}
