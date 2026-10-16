#include "game.h"

/* Returns the texture pool cache's pointer for the given entry. */
void *TexturePool_GetKey(s32 entry)
{
    LibCache *cache = (LibCache *)g_texturePool;

    return Lib_CacheGetKey(cache, entry);
}
