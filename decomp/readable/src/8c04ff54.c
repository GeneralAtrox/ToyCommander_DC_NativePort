#include "game.h"

/* Returns the data that follows a block's header and stores the block's data size and its two info words. */
void *Anim_GetBlockData(AnimFile *anim, u32 index, u32 *size, u32 *info_a, u32 *info_b)
{
    AnimBlock *block;

    block = Anim_GetBlock(anim, index);
    *size = block->size - (u32)sizeof(AnimBlock);
    *info_a = block->info_a;
    *info_b = block->info_b;
    return (u8 *)block + sizeof(AnimBlock);
}
