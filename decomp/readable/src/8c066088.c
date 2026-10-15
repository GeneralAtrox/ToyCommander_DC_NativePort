#include "game.h"

/* Drops one reference to an asset cache entry. */
void Asset_Release(s32 entry)
{
    Lib_CacheRelease(&g_effectCache, entry);
}
