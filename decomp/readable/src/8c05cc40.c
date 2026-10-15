#include "game.h"

/* Returns the model cache value for mesh, looked up in g_modelCache. */
u32 Model_GetCacheValue(Mesh *mesh)
{
    return Lib_CacheGetUserData(&g_modelCache, (s32)(uintptr_t)mesh);
}
