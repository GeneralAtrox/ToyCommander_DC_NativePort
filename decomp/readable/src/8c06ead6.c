#include "game.h"

/* Calls the cache's visit function with the entry of every node, head first. */
void Lib_CacheForEach(LibCache *cache)
{
    LibCacheNode *node;

    if (cache->visit == NULL) {
        return;
    }
    for (node = cache->head; node != NULL; node = node->next) {
        cache->visit(node->entry);
    }
}
