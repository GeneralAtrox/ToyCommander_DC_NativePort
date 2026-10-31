#include "game.h"

/* The slot pool word that follows g_libGripIconPvr: word 0 the slot array (2000-byte slots), word 0x10 the
 * slot count. */
static u8 *slot_pool(void)
{
    return *(u8 **)((u8 *)g_libGripIconPvr + 0x288);
}

/* Slot words: 0x6c the opened handle, 0x70 the state (0 free, 2 in use). */
static u32 *slot_handle(u8 *slot)
{
    return (u32 *)(slot + 0x6c);
}

static u32 *slot_state(u8 *slot)
{
    return (u32 *)(slot + 0x70);
}

/* Takes a free 2000-byte slot from the pool (or allocates one when there is no pool), clears it and opens
 * param_1 into it. Returns the slot, or 0 when none is free or the open fails. */
s32 Lib_MovieOpenStreamSlot(void *path)
{
    u32 param_1 = (u32)(uintptr_t)path;
    u8 *pool = slot_pool();
    u8 *slot;
    u32 handle;

    if (pool != NULL && *(u8 **)pool != NULL) {
        s32 index;

        slot = *(u8 **)pool;
        for (index = 0; index < *(s32 *)(pool + 0x10); index++) {
            if (*slot_state(slot) == 0) {
                break;
            }
            slot += 2000;
        }
        if (index >= *(s32 *)(pool + 0x10)) {
            return 0;
        }
    } else {
        slot = (u8 *)Mem_Calloc(1, 2000, 0);
        if (slot == NULL) {
            return 0;
        }
    }

    Lib_MemFill(slot, 0, 2000);
    handle = ((u32 (*)(u32))Sdk_MovieGdFsOpen)(param_1);
    *slot_handle(slot) = handle;
    if (handle != 0) {
        *slot_state(slot) = 2;
        return (s32)(uintptr_t)slot;
    }

    /* A slot not taken from the pool was allocated here: give it back. */
    pool = slot_pool();
    if (pool == NULL || *(u8 **)pool == NULL) {
        Mem_Free(slot);
    }
    return 0;
}
