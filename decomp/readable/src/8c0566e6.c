#include "game.h"

/* Looks up the texture pool's cache entry for the given key. */
void TexturePool_GetKey(s32 entry)
{
    LibCache *cache = (LibCache *)g_texturePool;

    (void)Lib_CacheGetKey(cache, entry);
}
