#include "game.h"

/* Allocates a 0x34-byte block, filled from the template at param_1 (or zeroed when param_1 is null).
 * Writes 0x34 to *param_2 when param_2 is non-null. Returns the block, or 0 if the allocation failed. */
s32 fn_8c073838(s32 param_1, u32 param_2)
{
    void *block;
    u32 *size_out;

    block = Mem_AllocAligned(0x34u);
    if (block == 0) {
        return 0;
    }

    if (param_1 != 0) {
        Mem_Copy(block, (const void *)(uintptr_t)param_1, 0x34u);
    } else {
        Mem_Zero(block, 0x34u);
    }

    if (param_2 != 0u) {
        size_out = (u32 *)(uintptr_t)param_2;
        *size_out = 0x34u;
    }

    return (s32)(uintptr_t)block;
}
