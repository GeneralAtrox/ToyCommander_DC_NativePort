#include "game.h"

/* Takes one reference on the node that holds entry. entry 0 means nothing to ref.
 * r6 is not used here: the caller reads back the value it had on entry. */
void Lib_CacheAddRef(LibCache *cache, s32 entry)
{
    LibCacheNode *node = NULL;
    u32 callerValue = sh4_r(6);

    if (entry != 0) {
        node = Lib_CacheFindEntry(cache, entry);
        if (node != NULL) {
            node->refCount += 1;
        }
        sh4_set_r(4, (u32)(uintptr_t)node);
    }
    sh4_set_r(6, callerValue);
}
