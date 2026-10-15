#include "game.h"

/* Frees the block whose pointer is stored at *slot (if any), then clears the slot. */
void Mem_FreePtr(void **ptr)
{
    u32 param_1 = (u32)(uintptr_t)ptr;
    u32 *slot;
    u32 block;

    if (param_1 == 0) {
        return;
    }
    slot = (u32 *)(uintptr_t)param_1;
    block = *slot;
    if (block == 0) {
        return;
    }
    Mem_FreeAligned((void *)(uintptr_t)block);
    *slot = 0;
}
