#include "game.h"

/* Calls each node's reload function in list order, storing the new entry in the node. Does nothing when the cache has no reload function or no nodes. */
void Lib_CacheReloadAll(LibCache *cache)
{
    LibCacheNode *node;

    if (cache->reload == NULL) {
        return;
    }
    node = cache->head;
    if (node == NULL) {
        return;
    }
    do {
        node->entry = cache->reload(node->entry, (u8 *)node + LIB_CACHE_NODE_KEY, &node->userData);
        node = node->next;
    } while (node != NULL);
}
