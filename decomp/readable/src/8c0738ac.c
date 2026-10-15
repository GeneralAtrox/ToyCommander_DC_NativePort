#include "game.h"

/* Takes one more reference on the material cache entry. */
void Lib_ResCacheAddRef(s32 entry)
{
    s32 savedEntry;

    savedEntry = entry;
    Lib_CacheAddRef(&g_libMaterialCache, savedEntry);
}
