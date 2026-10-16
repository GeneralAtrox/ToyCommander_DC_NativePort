#include "game.h"

/* Frees a cache node and the directory buffer it holds (the buffer may not have been allocated yet). */
static void DirCache_FreeNode(DirCacheNode *node)
{
    if (node->dirbuf != 0) {
        Mem_FreeAligned(node->dirbuf);
    }
    Mem_FreeAligned(node);
}

/* Reads the directory at path into a new cache node and appends the node to g_dirCache.
 * Returns the node, or 0 when the directory is empty or a step fails (all memory is released). */
DirCacheNode *DirCache_AddDir(const char *path)
{
    DirCacheNode *node;
    DirCacheNode *last;
    GDFS_DIRREC dirRec;
    s32 count;

    count = Fs_LoadDirCount(path);
    if (count <= 0) {
        return 0;
    }

    node = Mem_AllocAligned((u32)sizeof(DirCacheNode));
    if (node == 0) {
        return 0;
    }

    node->dirbuf = Mem_AllocAligned((u32)FS_DIRREC_SIZE(count));
    if (node->dirbuf == 0) {
        DirCache_FreeNode(node);
        return 0;
    }

    node->next = 0;
    Shc_StrCpyUnaligned(node->path, path, (u32)(uintptr_t)path);

    dirRec = gdFsCreateDirhn(node->dirbuf, count);
    node->dirrec = (FsDirRec *)dirRec;
    if (dirRec == 0) {
        DirCache_FreeNode(node);
        return 0;
    }

    if (gdFsLoadDir(path, dirRec) != 0) {
        DirCache_FreeNode(node);
        return 0;
    }

    last = g_dirCache;
    if (last == 0) {
        g_dirCache = node;
        return node;
    }
    while (last->next != 0) {
        last = last->next;
    }
    last->next = node;
    return node;
}
