#include "game.h"

/* Sums the sizes of the entries in a block list. Each entry's size word is
   stored in its first u32; the cursor advances by the size rounded down to a
   multiple of 4. The total starts at 8 and wraps as u32. */
u32 Anim_GetFileSize(const AnimFile *anim)
{
    s32 param_1 = (s32)(uintptr_t)anim;
    u32 *block = (u32 *)(uintptr_t)param_1;
    u32 count = block[1];
    u8 *cursor = (u8 *)(block + 2);
    u32 total = 8;
    u32 i;

    for (i = 0; i < count; i++) {
        u32 size = *(u32 *)cursor;

        total += size;
        cursor += (size >> 2) << 2;
    }
    return (s32)total;
}
