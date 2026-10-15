#include "game.h"

/* Record handler for kinds 200, 202 and 203. Its arguments are the record's three first words, a pointer to
 * info, then the bytes left, the flags so far and the value of info. */
typedef void (*RecordHandlerFn)(u32 type, u32 word1, u32 word2, u32 *info, u32 remaining, u32 flags, u32 info_value);

/* The record handler's address is the word 0x18 bytes into g_timeStep (0 = no handler). */
static u32 get_record_handler(void)
{
    return *(u32 *)((u8 *)&g_timeStep + 0x18);
}

/* The result bit a handled record of this kind sets. */
static u32 record_kind_flag(u32 type)
{
    if (type == ANIM_REC_200) {
        return 0x40u;
    }
    if (type == ANIM_REC_203) {
        return 0x80u;
    }
    return 0x20u;
}

/* Calls the record handler with the record's words, if a handler is set. */
static void call_record_handler(u8 *record, u32 remaining, u32 flags, u32 *info)
{
    u32 handler_addr = get_record_handler();
    RecordHandlerFn handler;

    if (handler_addr == 0) {
        return;
    }
    handler = (RecordHandlerFn)(uintptr_t)handler_addr;
    handler(*(u32 *)record, *(u32 *)(record + 4), *(u32 *)(record + 8), info, remaining, flags, *info);
}

/* Walks the records of an animation's block data: kinds 200, 202 and 203 go to the record handler and set a
 * flag bit; kinds 1 and 2 end the walk. Returns the flags, or 0 when no handler is set. */
u32 Anim_DispatchEvents(AnimFile *anim, u32 index)
{
    u32 param_r4 = (u32)(uintptr_t)anim;
    u32 remaining;
    u32 flags;
    u32 info;
    u8 *record;
    u32 type;
    u32 record_size;

    if (get_record_handler() == 0) {
        return 0;
    }

    remaining = 0;
    /* The flags word is also Anim_GetBlockData's info_b output; it is cleared before the walk. */
    record = (u8 *)Anim_GetBlockData((AnimFile *)(uintptr_t)param_r4, index, &remaining, &info, &flags);
    flags = 0;
    while (remaining != 0) {
        type = *(u32 *)record;
        if (type == ANIM_REC_POSE || type == ANIM_REC_BITS) {
            remaining = 0;
        } else if (type == ANIM_REC_FLAGS) {
            record_size = (u32)Anim_RecordSize(ANIM_REC_FLAGS);
            record += record_size;
            remaining -= record_size;
        } else if (type == ANIM_REC_200 || type == ANIM_REC_202 || type == ANIM_REC_203) {
            record_size = (u32)Anim_RecordSize((s32)type);
            call_record_handler(record, remaining, flags, &info);
            flags |= record_kind_flag(type);
            record += record_size;
            remaining -= record_size;
        }
    }
    return flags;
}
