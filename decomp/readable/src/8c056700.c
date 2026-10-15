#include "game.h"

/* Drops one reference to the entry in the texture pool's cache. */
void TexturePool_LimitRef(s32 entry)
{
    LibCache *cache = (LibCache *)g_texturePool;

    Lib_CacheLimitRef(cache, entry);
}
