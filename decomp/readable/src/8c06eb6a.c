#include "game.h"

/* Takes one reference on the node that holds entry. entry 0 means nothing to ref. */
void Lib_CacheAddRef(LibCache *cache, s32 entry)
{
    LibCacheNode *node;

    if (entry == 0) {
        return;
    }

    node = Lib_CacheFindEntry(cache, entry);
    if (node != NULL) {
        node->refCount += 1;
    }
}
