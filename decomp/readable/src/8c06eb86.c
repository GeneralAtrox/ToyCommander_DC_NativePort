#include "game.h"

/* Drops a cache entry's reference count to 1 if it is above 1, keeping it alive. */
void Lib_CacheLimitRef(LibCache *cache, s32 entry)
{
    LibCacheNode *node;

    if (entry == 0) {
        return;
    }

    node = Lib_CacheFindEntry(cache, entry);
    if (node == NULL) {
        return;
    }

    if (node->refCount > 1) {
        node->refCount = 1;
    }
}
