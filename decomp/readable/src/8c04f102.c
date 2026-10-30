#include "game.h"

/* Frees a block from the aligned allocator. The byte just before the aligned pointer holds the signed distance back
 * to the start of the original allocation, and syFree takes that start address. */
void Mem_FreeAligned(void *block)
{
    u8 *user;
    s8 back_offset;
    u32 raw_block;

    if (block == NULL) {
        sh4_set_t(1);
        return;
    }
    user = (u8 *)block;
    back_offset = (s8)user[-1];
    raw_block = (u32)(uintptr_t)user - (u32)(s32)back_offset;
    sh4_set_r(4, raw_block);
    sh4_set_t(0);
    syFree((void *)(uintptr_t)raw_block);
}
