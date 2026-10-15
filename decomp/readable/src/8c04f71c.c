#include "game.h"

/* Returns the string at position index of a list of NUL-free strings separated by control characters
 * (bytes below 0x20). Returns 0 if index is out of range. */
const char *StrList_Get(const char *data, s32 size, s32 index)
{
    const char *p = data;
    s32 remaining = index;

    if (index < 0 || index >= size) {
        return 0;
    }
    while (remaining > 0) {
        u8 c = *(const u8 *)p;

        p++;
        if (c < 0x20) {
            remaining--;
        }
    }
    return p;
}
