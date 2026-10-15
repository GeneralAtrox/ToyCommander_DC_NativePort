#include "game.h"

// Counts the control characters (bytes below 0x20) in the first `size` bytes of `data`.
s32 StrList_CountSeparators(const char *data, u32 size)
{
    const u8 *bytes = (const u8 *)data;
    s32 count = 0;
    u32 i;

    for (i = 0; i < size; i++) {
        if (bytes[i] < 0x20) {
            count++;
        }
    }
    return count;
}
