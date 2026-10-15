#include "game.h"

/* Allocates count * size bytes and zeroes them. Returns 0 and does not zero anything if the allocation fails. */
void *Mem_Calloc(s32 count, s32 size, u32 unused)
{
    u32 total;
    void *block;

    (void)unused;
    total = (u32)count * (u32)size;
    block = Mem_Alloc(total);
    if (block != 0) {
        Mem_Zero(block, total);
    }
    return block;
}
