#include "game.h"

/* Takes one more reference on the model cache entry; the cache frees it when the last reference goes. */
void Model_AddRef(s32 entry)
{
    Lib_CacheAddRef(&g_modelCache, entry);
}
