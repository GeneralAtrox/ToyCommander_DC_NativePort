#include "game.h"

/* Sums the second word of every block in an .A5D anim file. Each block starts with
 * a size word (its low two bits are not part of the size) followed by the value to add. */
u32 Anim_SumInfoA(const AnimFile *anim)
{
    const u32 *block = (const u32 *)((const u8 *)anim + sizeof(AnimFile));
    u32 total = 0;
    u32 i;

    for (i = 0; i < anim->block_count; i++) {
        u32 size = block[0];
        u32 value = block[1];

        total += value;
        block = (const u32 *)((const u8 *)block + (size & ~3u));
    }

    return total;
}
