#include "game.h"

/* Frees a cached directory list: the nodes after this one first, then this node's
 * directory block (if it has one) and the node itself. */
void DirCache_FreeList(DirCacheNode *node)
{
    if (node == NULL) {
        return;
    }

    DirCache_FreeList(node->next);

    if (node->dirbuf != NULL) {
        Mem_FreeAligned(node->dirbuf);
    }
    Mem_FreeAligned(node);
}
