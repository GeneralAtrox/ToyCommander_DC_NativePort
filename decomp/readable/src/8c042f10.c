#include "game.h"

/* Starts a script thread from the slot pool and returns its index. A child (SCRIPT_START_CHILD) or sibling
 * takes the given thread as its parent, a replacement (SCRIPT_START_REPLACE) takes the given thread's parent.
 * Child and sibling threads run their first step now. Thread records are SLOT_ITEM_SIZE bytes: the words
 * used here are the flags (0x00), child count (0x04), entity (0x08), serial (0x0c), parent index (0x10),
 * parent serial (0x14), pc (0x18), code start (0x1c), data (0x20) and end (0x24). */
s32 Script_StartThread(s32 entity_id, s32 script_id, s32 thread, s32 mode)
{
    SlotPool *pool;
    GameWorld *world;
    ScriptBlob *blob;
    u8 *record;
    u8 *source;
    u8 *parent_record;
    s32 parent_index = thread;
    u32 parent_serial = sh4_r(8);
    s32 new_thread;

    if (script_id == 0) {
        return -1;
    }

    pool = g_slotPool;
    if (thread == SCRIPT_NO_THREAD) {
        parent_serial = (u32)SCRIPT_NO_THREAD;
    } else {
        source = pool->items + SLOT_ITEM_SIZE * thread;
        if (mode == SCRIPT_START_CHILD) {
            parent_serial = *(u32 *)(source + 0x0c);
        } else if (mode == SCRIPT_START_REPLACE || mode == SCRIPT_START_SIBLING) {
            parent_serial = *(u32 *)(source + 0x14);
            parent_index = *(s32 *)(source + 0x10);
        }
    }

    /* A free slot: the pool's free hint, else the first slot whose first word is 0. */
    if (pool->free_hint != NULL) {
        record = (u8 *)pool->free_hint;
        pool->free_hint = NULL;
        new_thread = Shc_DivS32((u32)SLOT_ITEM_SIZE, (u32)(record - pool->items));
    } else {
        record = pool->items;
        for (new_thread = 0; new_thread < pool->capacity; new_thread++) {
            if (*(u32 *)record == 0u) {
                break;
            }
            record += SLOT_ITEM_SIZE;
        }
    }

    world = g_world;
    blob = WORLD_SCRIPT_BLOBS(world)[script_id - 1];
    *(u32 *)(record + 0x20) = (u32)(uintptr_t)((u8 *)blob + blob->data_offset);
    *(u32 *)(record + 0x24) = (u32)(uintptr_t)((u8 *)blob + blob->end_offset);
    *(u32 *)(record + 0x1c) = (u32)(uintptr_t)blob->code;
    *(u32 *)(record + 0x00) = SCRIPT_THREAD_ACTIVE;
    if (mode == SCRIPT_START_REPLACE) {
        *(u32 *)(record + 0x00) |= SCRIPT_THREAD_REPLACE;
    }

    *(u32 *)(record + 0x04) = 0u;
    *(s32 *)(record + 0x08) = entity_id;
    *(u32 *)(record + 0x0c) = pool->unknown_14;
    pool->unknown_14 += 1u;
    *(s32 *)(record + 0x10) = parent_index;
    *(u32 *)(record + 0x14) = parent_serial;
    pool->used += 1;
    *(u32 *)(record + 0x18) = (u32)(uintptr_t)blob->code;

    if (mode == SCRIPT_START_REPLACE && parent_index == SCRIPT_NO_THREAD) {
        Entity_SetScriptThread(entity_id, new_thread);
    }

    if (parent_index != SCRIPT_NO_THREAD) {
        parent_record = pool->items + SLOT_ITEM_SIZE * parent_index;
        *(u32 *)(parent_record + 0x04) += 1u;
    }

    if (mode == SCRIPT_START_CHILD || mode == SCRIPT_START_SIBLING) {
        Script_Run(blob->code, new_thread);
    }

    return new_thread;
}
