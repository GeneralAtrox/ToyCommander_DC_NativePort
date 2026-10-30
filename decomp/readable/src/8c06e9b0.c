#include "game.h"

/* Returns the entry for key and takes a reference on its node. On a miss, a new node is allocated, its key copied
 * in and its entry loaded; a failed load frees the node again. */
s32 Lib_CacheAcquire(LibCache *cache, u32 key, u32 arg)
{
    LibCacheNode *node;
    LibCacheNode *newNode;
    u32 nodeSize;
    s32 entry;

    node = Lib_CacheFindKey(cache, key);
    if (node != NULL) {
        node->refCount++;
        sh4_set_r(4, (u32)(uintptr_t)node);
        return node->entry;
    }

    if (cache->load == NULL) {
        sh4_set_r(4, 0);
        return 0;
    }

    nodeSize = (u32)cache->keySize + LIB_CACHE_NODE_KEY;
    newNode = (LibCacheNode *)Mem_AllocAligned(nodeSize);
    if (newNode == NULL) {
        sh4_set_r(4, nodeSize);
        return 0;
    }

    if (cache->copyKey != NULL) {
        cache->copyKey((u8 *)newNode + LIB_CACHE_NODE_KEY, key);
    }

    entry = cache->load(key, &newNode->userData, arg);
    newNode->entry = entry;
    if (entry == 0) {
        Mem_FreeAligned(newNode);
        /* Mem_FreeAligned leaves r4 advanced; the caller sees that value. */
        sh4_set_r(4, sh4_r(4));
        return 0;
    }

    newNode->refCount = 1;
    newNode->next = cache->head;
    cache->head = newNode;
    sh4_set_r(4, key);
    return entry;
}
