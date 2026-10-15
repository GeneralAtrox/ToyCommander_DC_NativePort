#include "game.h"

/* Blocks are stored back to back after the AnimFile header; each block's size
 * gives the distance to the next one. Returns 0 if index is past the last block. */
AnimBlock *Anim_GetBlock(AnimFile *anim, u32 index)
{
    AnimBlock *block;
    u32 steps;

    if (index >= anim->block_count) {
        return 0;
    }
    block = (AnimBlock *)(anim + 1);
    for (steps = index; steps != 0; steps--) {
        block = (AnimBlock *)((u8 *)block + block->size);
    }
    return block;
}
