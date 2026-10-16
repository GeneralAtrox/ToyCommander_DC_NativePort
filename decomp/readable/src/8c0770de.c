#include "game.h"

/* Finds the record whose key (word 0x1c, records 0x54 bytes apart) equals param_2 in the list of the object
 * param_1. An object with flag 0x10000 (word 0x5c) takes its list from the object Lib_WindowFindItem returns instead.
 * Returns the record, or 0 when there is none. */
LibWinItem *Lib_WindowFindClientItem(LibWindow *window, s32 itemId)
{
    s32 param_1 = (s32)(uintptr_t)window;
    s32 search_key = itemId;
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
        owner = (u8 *)(uintptr_t)(s32)(uintptr_t)Lib_WindowFindItem((LibWindow *)(uintptr_t)param_1, 0x70000001);
        if (owner == NULL) {
            return (LibWinItem *)(uintptr_t)0;
        }
        records = *(u8 **)(owner + 0x24);
        count = *(s32 *)(owner + 0x2c);
    }

    while (count > 0) {
        if (*(s32 *)(records + 0x1c) == *key_slot) {
            return (LibWinItem *)(uintptr_t)((s32)(uintptr_t)records);
        }
        records = records + 0x54;
        count = count - 1;
    }

    return (LibWinItem *)(uintptr_t)0;
}
