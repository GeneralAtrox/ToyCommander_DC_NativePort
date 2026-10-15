#include "game.h"

/* Clears the texture pool's cache, unless the pool is busy. */
void TexturePool_Clear(void)
{
    if (g_texturePoolBusy != 0u) {
        return;
    }

    Lib_CacheClear((LibCache *)g_texturePool);
}
