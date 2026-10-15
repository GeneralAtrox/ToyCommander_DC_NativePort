#include "game.h"

/* Adds a running offset to each of the first `count` table words. The offset
   starts at `base` and drops by 4 for every entry. */
void Reloc_VarOffsets(u32 *table, s32 count, u8 *base)
{
    u32 offset;
    s32 i;

    offset = (u32)(uintptr_t)base;
    for (i = 0; i < count; i++) {
        table[i] += offset;
        offset -= 4u;
    }
}
