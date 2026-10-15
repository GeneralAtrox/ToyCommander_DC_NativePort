#include "game.h"

/* Allocates an aligned block of 'size' bytes and hands it out through both output pointers.
 * Returns 1 on success, 0 if the allocation failed (outputs untouched). */
s32 Sound_AllocCallback(void **out_a, void **out_b, u32 size)
{
    void *block = Mem_AllocAligned(size);

    if (block == NULL) {
        return 0;
    }
    *out_a = block;
    *out_b = block;
    return 1;
}
