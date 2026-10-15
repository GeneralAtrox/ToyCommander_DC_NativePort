#include "game.h"

/* Marks the texture pool busy and hands its backing buffer to the loader. */
void TexturePool_Begin(void)
{
    g_texturePoolBusy = 1u;
    Lib_CacheForEach((LibCache *)g_texturePool);
}
