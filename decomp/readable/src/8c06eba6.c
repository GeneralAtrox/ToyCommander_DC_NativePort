#include "game.h"

/* Returns the user data of the cache node holding entry, or 0 if there is no such node. */
u32 Lib_CacheGetUserData(LibCache *cache, s32 entry)
{
    LibCacheNode *node;

    if (entry == 0) {
        return 0;
    }
    node = Lib_CacheFindEntry(cache, entry);
    if (node == 0) {
        return 0;
    }
    return node->userData;
}
