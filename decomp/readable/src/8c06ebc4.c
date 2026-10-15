#include "game.h"

/* Returns the key of the cache node holding entry (NULL if entry is 0 or no node holds it). */
void *Lib_CacheGetKey(LibCache *cache, s32 entry)
{
    LibCacheNode *node;
    u32 saved_pr = 0u;

    (void)&saved_pr;

    if (entry == 0) {
        return 0;
    }

    node = Lib_CacheFindEntry(cache, entry);

    if (node == 0) {
        return 0;
    }

    return (void *)((u8 *)node + LIB_CACHE_NODE_KEY);
}
