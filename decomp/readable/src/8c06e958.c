#include "game.h"

/* Walks the cache's node list and returns the first node whose key the compare function accepts. */
LibCacheNode *Lib_CacheFindKey(LibCache *cache, u32 key)
{
    LibCacheCompareFunc compare;
    LibCacheNode *node;

    compare = cache->compare;
    if (compare == NULL) {
        return NULL;
    }

    node = cache->head;
    while (node != NULL) {
        if (compare((u8 *)node + LIB_CACHE_NODE_KEY, key) == 0) {
            return node;
        }
        node = node->next;
    }
    return NULL;
}
