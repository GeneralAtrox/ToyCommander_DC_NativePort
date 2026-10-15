#include "game.h"

/* Drops one reference to the cache node holding entry. The last reference calls the cache's freeEntry hook,
 * unlinks the node and frees it. */
void Lib_CacheRelease(LibCache *cache, s32 entry)
{
    LibCacheNode *prev = NULL;
    LibCacheNode *node;
    LibCacheFreeFunc freeEntry;

    if (entry == 0) {
        return;
    }

    node = cache->head;
    while (node != NULL && node->entry != entry) {
        prev = node;
        node = node->next;
    }
    if (node == NULL) {
        return;
    }

    node->refCount -= 1;
    if (node->refCount > 0) {
        return;
    }

    freeEntry = cache->freeEntry;
    if (freeEntry != NULL) {
        /* The hook is called with the node's entry and the released entry as its two arguments. */
        ((void (*)(s32, s32))freeEntry)(node->entry, entry);
    }

    if (cache->head == node) {
        cache->head = node->next;
    } else {
        prev->next = node->next;
    }

    Mem_FreeAligned(node);
}
