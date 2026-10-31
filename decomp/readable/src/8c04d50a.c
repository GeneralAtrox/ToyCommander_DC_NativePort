#include "game.h"

/* Frees a cached directory list: the nodes after this one first, then this node's
 * directory block (if it has one) and the node itself. T goes back as the last
 * comparison left it, or as the block's free left it when the block was freed. */
void DirCache_FreeList(DirCacheNode *node)
{
    u32 caller_r13;
    u32 t_flag;

    if (node == NULL) {
        sh4_set_t(node == NULL);
        return;
    }

    caller_r13 = sh4_r(13);
    sh4_set_r(13, (u32)(uintptr_t)node);
    sh4_set_t(0);
    DirCache_FreeList(node->next);

    t_flag = node->dirbuf == NULL;
    if (!t_flag) {
        sh4_set_t(t_flag);
        Mem_FreeAligned(node->dirbuf);
        t_flag = sh4_t();
    }

    sh4_set_r(13, caller_r13);
    sh4_set_t(t_flag);
    Mem_FreeAligned(node);
}
