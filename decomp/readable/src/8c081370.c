#include "game.h"

/* Calls the input hook and polls the pads. Returns 1 if a pad in use (slots 3 down to 0) has any button of
 * buttonMask pressed this poll (after polling it again), else 0. */
u32 Lib_InputAnyButtonPressed(u32 buttonMask)
{
    u32 mask = buttonMask;
    s32 index;
    PadSlot *slot;
    u32 type;

    if (g_inputHookFn != 0) {
        g_inputHookFn((void *)(uintptr_t)mask);
    }

    Pad_PollAll();

    for (index = PAD_SLOT_COUNT - 1; index >= 0; index--) {
        slot = &g_pads[index];
        type = slot->type;
        if (type != 0u && (type & PAD_SLOT_ABSENT) == 0u) {
            if ((slot->pressed & mask) != 0u) {
                Pad_PollAll();
                return 1u;
            }
        }
    }
    return 0u;
}
