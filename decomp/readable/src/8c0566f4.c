#include "game.h"

/* Takes one reference on a texture pool entry; the pool itself is a LibCache. */
void TexturePool_AddRef(s32 entry)
{
    LibCache *pool = (LibCache *)g_texturePool;

    Lib_CacheAddRef(pool, entry);
}
