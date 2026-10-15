#include "game.h"

/* Finds the record whose key (word 0x1c, records 0x54 bytes apart) equals param_2 in the list of the object
 * param_1. An object with flag 0x10000 (word 0x5c) takes its list from the object fn_8c077098 returns instead.
 * Returns the record, or 0 when there is none. */
s32 fn_8c0770de(s32 param_1, s32 param_2)
{
    s32 search_key = param_2;
    s32 *key_slot = &search_key;
    u8 *owner = (u8 *)(uintptr_t)param_1;
    u8 *records;
    s32 count;
    u32 flags;

    flags = *(u32 *)(owner + 0x5c);
    if ((flags & 0x10000u) == 0u) {
        records = *(u8 **)(owner + 0x20);
        count = *(s32 *)(owner + 0x4);
    } else {
        owner = (u8 *)(uintptr_t)fn_8c077098(param_1, 0x70000001);
        if (owner == NULL) {
            return 0;
        }
        records = *(u8 **)(owner + 0x24);
        count = *(s32 *)(owner + 0x2c);
    }

    while (count > 0) {
        if (*(s32 *)(records + 0x1c) == *key_slot) {
            return (s32)(uintptr_t)records;
        }
        records = records + 0x54;
        count = count - 1;
    }

    return 0;
}
