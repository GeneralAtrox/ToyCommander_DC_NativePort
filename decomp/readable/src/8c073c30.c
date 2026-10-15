#include "game.h"

/* Returns the string at position 'index' in a run of NUL-terminated strings,
 * or 0 when index is past the end of the list (index >= count). */
const char *Lib_StrListGet(const char *list, s32 count, s32 index)
{
    const char *str = list;
    s32 i;

    if (index >= count) {
        return 0;
    }
    if (index <= 0) {
        return str;
    }
    for (i = 0; i < index; i++) {
        while (*str != '\0') {
            str++;
        }
        str++;
    }
    return str;
}
