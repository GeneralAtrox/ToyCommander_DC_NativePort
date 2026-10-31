#include "game.h"

/* Allocates a 0x34-byte block, filled from the template at param_1 (or zeroed when param_1 is null).
 * Writes 0x34 to *param_2 when param_2 is non-null. Returns the block, or 0 if the allocation failed. */
void *Lib_BlockCreate(void *template_data, void *size_out)
{
    s32 param_1 = (s32)(uintptr_t)template_data;
    u32 param_2 = (u32)(uintptr_t)size_out;
    void *block;
    u32 *size_out_local;

    block = Mem_AllocAligned(0x34u);
    if (block == 0) {
        return (void *)(uintptr_t)0;
    }

    if (param_1 != 0) {
        Mem_Copy(block, (const void *)(uintptr_t)param_1, 0x34u);
    } else {
        Mem_Zero(block, 0x34u);
    }

    if (param_2 != 0u) {
        size_out_local = (u32 *)(uintptr_t)param_2;
        *size_out_local = 0x34u;
    }

    return (void *)(uintptr_t)((s32)(uintptr_t)block);
}
