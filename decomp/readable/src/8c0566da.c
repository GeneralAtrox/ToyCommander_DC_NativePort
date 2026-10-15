#include "game.h"

/* Returns a texture to g_texturePool. */
void Texture_Release(SpriteTexture *tex)
{
    LibCache *pool = (LibCache *)g_texturePool;

    Lib_CacheRelease(pool, (s32)(uintptr_t)tex);
}
