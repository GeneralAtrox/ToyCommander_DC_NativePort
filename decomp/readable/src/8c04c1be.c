#include "game.h"

/* Frees a block: tries the heap first, and falls back to syFree when Heap_Free returns 0. The caller's r5 and r6
 * are passed on unchanged, as the original does. */
void Mem_Free(void *ptr)
{
    u32 caller_arg1 = sh4_r(5);
    u32 caller_arg2 = sh4_r(6);
    s32 result;

    sh4_set_r(5, caller_arg1);
    sh4_set_r(6, caller_arg2);
    result = Heap_Free(ptr);
    sh4_set_r(5, caller_arg1);
    sh4_set_r(6, caller_arg2);

    if (result != 0) {
        sh4_set_t(0);
        return;
    }
    sh4_set_r(4, (u32)(uintptr_t)ptr);
    sh4_set_r(5, caller_arg1);
    sh4_set_r(6, caller_arg2);
    sh4_set_t(1);
    syFree(ptr);
    sh4_set_r(5, caller_arg1);
    sh4_set_r(6, caller_arg2);
}
