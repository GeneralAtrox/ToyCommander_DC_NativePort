#include "game.h"

/* Forwards the caller's argument, read from the word 12 bytes below param_1, to Coll_CompareRecord
 * together with param_r5. The entry argument is also saved in this function's own frame slot. */
void Lib_CacheForwardField(void *node, u32 arg)
{
    s32 param_1 = (s32)(uintptr_t)node;
    u32 frame_arg;
    u32 *frame_slot;
    u32 *source;
    u32 value;

    frame_slot = &frame_arg;
    *frame_slot = (u32)param_1;

    source = (u32 *)(uintptr_t)((u32)param_1 - 12u);
    value = *source;
    (void)Coll_CompareRecord((void *)(uintptr_t)value, (void *)(uintptr_t)arg);
}
