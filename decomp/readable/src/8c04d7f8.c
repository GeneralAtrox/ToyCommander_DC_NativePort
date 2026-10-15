#include "game.h"

/* Returns the cached directory record for path (case-insensitive match), or 0 if none is cached. */
FsDirRec *DirCache_Find(const char *path)
{
    DirCacheNode *node;

    node = g_dirCache;
    while (node != 0) {
        if (Str_CompareNoCase(node->path, path) == 0) {
            return node->dirrec;
        }
        node = node->next;
    }
    return 0;
}
