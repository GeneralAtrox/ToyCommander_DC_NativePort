#include "game.h"

/* Walks the cache's node list and returns the node holding 'entry', or 0. */
LibCacheNode *Lib_CacheFindEntry(LibCache *cache, s32 entry)
{
    LibCacheNode *node;

    node = cache->head;
    while (node != 0) {
        if (node->entry == entry) {
            return node;
        }
        node = node->next;
    }
    return 0;
}
