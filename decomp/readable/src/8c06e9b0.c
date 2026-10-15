#include "game.h"

/* Returns the entry for key and takes a reference on its node. On a miss, a new node is allocated, its key copied
 * in and its entry loaded; a failed load frees the node again. */
s32 Lib_CacheAcquire(LibCache *cache, u32 key, u32 arg)
{
    LibCacheNode *node;
    LibCacheNode *newNode;
    s32 entry;

    node = Lib_CacheFindKey(cache, key);
    if (node != NULL) {
        node->refCount++;
        return node->entry;
    }

    if (cache->load == NULL) {
        return 0;
    }

    newNode = (LibCacheNode *)Mem_AllocAligned((u32)cache->keySize + LIB_CACHE_NODE_KEY);
    if (newNode == NULL) {
        return 0;
    }

    if (cache->copyKey != NULL) {
        cache->copyKey((u8 *)newNode + LIB_CACHE_NODE_KEY, key);
    }

    entry = cache->load(key, &newNode->userData, arg);
    newNode->entry = entry;
    if (entry == 0) {
        Mem_FreeAligned(newNode);
        return 0;
    }

    newNode->refCount = 1;
    newNode->next = cache->head;
    cache->head = newNode;
    return newNode->entry;
}
