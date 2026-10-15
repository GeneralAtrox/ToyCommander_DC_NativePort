#include "game.h"

/* Frees a cache node that was not linked in, with its directory buffer. */
static void DirCache_ReleaseNode(DirCacheNode *node)
{
    if (node->dirbuf != NULL) {
        Mem_FreeAligned(node->dirbuf);
    }
    Mem_FreeAligned(node);
}

/* Reads the listing of a directory into a new cache node and appends the node to g_dirCache.
 * Returns the node, or NULL when nothing could be read (everything allocated is freed). */
DirCacheNode *DirCache_AddDir(const char *path)
{
    DirCacheNode *node;
    DirCacheNode *last;
    GDFS_DIRREC dirRec;
    s32 count;

    count = Fs_LoadDirCount();
    if (count <= 0) {
        return NULL;
    }

    node = (DirCacheNode *)Mem_AllocAligned((u32)sizeof(DirCacheNode));
    if (node == NULL) {
        return NULL;
    }

    node->dirbuf = Mem_AllocAligned((u32)FS_DIRREC_SIZE(count));
    if (node->dirbuf == NULL) {
        DirCache_ReleaseNode(node);
        return NULL;
    }

    node->next = NULL;
    Shc_StrCpyUnaligned(node->path, path, (u32)(uintptr_t)path);

    dirRec = gdFsCreateDirhn(node->dirbuf, count);
    node->dirrec = (FsDirRec *)dirRec;
    if (dirRec == NULL) {
        DirCache_ReleaseNode(node);
        return NULL;
    }

    if (gdFsLoadDir(path, dirRec) != 0) {
        DirCache_ReleaseNode(node);
        return NULL;
    }

    if (g_dirCache == NULL) {
        g_dirCache = node;
    } else {
        last = g_dirCache;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = node;
    }
    return node;
}
