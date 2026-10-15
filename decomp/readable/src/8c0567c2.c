#include "game.h"

/* Releases the texture pool: reloads the cache behind g_texturePool, then clears the busy flag. */
void TexturePool_End(void)
{
    Lib_CacheReloadAll((LibCache *)g_texturePool);
    g_texturePoolBusy = 0;
}
