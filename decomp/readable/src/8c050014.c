#include "game.h"

/* Total size of all blocks. Each block starts with a u32 holding its own size,
 * and the next block follows directly after it. */
u32 Anim_GetBlocksSize(const AnimFile *anim)
{
    const u8 *block;
    u32 total = 0;
    u32 i;

    block = (const u8 *)(anim + 1);
    for (i = 0; i < anim->block_count; i++) {
        u32 size = *(const u32 *)block;

        total += size;
        block += size;
    }
    return total;
}
