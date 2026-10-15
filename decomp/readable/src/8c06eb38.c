#include "game.h"

/* Walks the cache's node list when the cache can reload and its keys are 0x100 bytes. Always returns 0. */
s32 Lib_CacheScanNodes(LibCache *cache)
{
    LibCacheNode *node;

    if (cache->reload == NULL) {
        return 0;
    }
    if (cache->keySize != 0x100) {
        return 0;
    }

    node = cache->head;
    if (node == NULL) {
        return 0;
    }

    do {
        node = node->next;
    } while (node != NULL);

    return 0;
}
