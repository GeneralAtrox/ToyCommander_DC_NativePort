#include "game.h"

/* Acquires the material cache entry for desc (a reference is taken; the key is desc itself). */
void *Lib_ResCacheAcquire(const void *desc)
{
    const void *key = desc;

    return (void *)(uintptr_t)Lib_CacheAcquire(&g_libMaterialCache, (u32)(uintptr_t)key, 0);
}
