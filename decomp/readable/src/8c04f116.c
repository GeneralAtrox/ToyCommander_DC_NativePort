#include "game.h"

/* Allocates size bytes from the heap, aligned to 32 bytes. The byte just before the returned pointer holds the
 * distance back to the heap block, which Mem_FreeAligned subtracts again. */
void *Mem_AllocAligned32(u32 size)
{
    u32 block;
    u32 aligned;
    u8 *result;

    block = (u32)(uintptr_t)syMalloc(size + MEM_ALIGN_LARGE);
    if (block == 0) {
        return 0;
    }

    aligned = (block + MEM_ALIGN_LARGE) & ~(u32)(MEM_ALIGN_LARGE - 1);
    result = (u8 *)(uintptr_t)aligned;
    result[-1] = (u8)(aligned - block);
    return result;
}
