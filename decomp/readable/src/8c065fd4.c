#include "game.h"

/* Returns the effect definition for name, going through the effect cache. */
EffectDef *Effect_Acquire(const char *name)
{
    s32 entry = Lib_CacheAcquire(&g_effectCache, (u32)(uintptr_t)name, 0u);

    return (EffectDef *)(uintptr_t)entry;
}
