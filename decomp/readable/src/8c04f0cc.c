#include "game.h"

/* Allocates size bytes aligned to 4. The byte just before the returned block records how far the
 * block was moved up from the raw allocation. */
void *Mem_AllocAligned(u32 size)
{
    u32 raw_block;
    u32 aligned_block;
    u8 *header;

    raw_block = (u32)(uintptr_t)syMalloc(size + 4u);
    if (raw_block == 0) {
        return 0;
    }

    aligned_block = (raw_block + 4u) & ~3u;
    header = (u8 *)(uintptr_t)(aligned_block - 1u);
    *header = (u8)(aligned_block - raw_block);
    return (void *)(uintptr_t)aligned_block;
}
