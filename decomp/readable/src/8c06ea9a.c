#include "game.h"

/* Frees every node of the cache, releasing each entry through freeEntry when one is set,
 * then empties the cache. */
void Lib_CacheClear(LibCache *cache)
{
    LibCacheNode *node;
    LibCacheNode *next;

    node = cache->head;
    while (node != NULL) {
        next = node->next;
        if (cache->freeEntry != NULL) {
            cache->freeEntry(node->entry);
        }
        Mem_FreeAligned(node);
        node = next;
    }
    cache->head = NULL;
}
