#include "game.h"

/* Flushes the texture pool by scanning the cache nodes that live in g_texturePool. */
void TexturePool_Flush(void)
{
    LibCache *pool = (LibCache *)g_texturePool;

    (void)Lib_CacheScanNodes(pool);
}
