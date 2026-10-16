#include "game.h"

/* Forwards the caller's argument, read from the word 12 bytes below param_1, to fn_8c073798
 * together with param_r5. The entry argument is also saved in this function's own frame slot. */
void fn_8c07382c(s32 param_1, u32 param_r5)
{
    u32 frame_arg;
    u32 *frame_slot;
    u32 *source;
    u32 value;

    frame_slot = &frame_arg;
    *frame_slot = (u32)param_1;

    source = (u32 *)(uintptr_t)((u32)param_1 - 12u);
    value = *source;
    (void)fn_8c073798(value, param_r5);
}
