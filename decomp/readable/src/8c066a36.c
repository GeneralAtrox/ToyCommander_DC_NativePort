#include "game.h"

/* Claims the first free pad slot for the given port. Returns the slot index, or -1 if all slots are in use. */
s32 Pad_AllocSlot(u32 port)
{
    s32 i;
    PadSlot *slot;

    for (i = 0; i < PAD_SLOT_COUNT; i++) {
        slot = &g_pads[i];
        if (slot->type == 0) {
            Mem_Zero(slot, sizeof(PadSlot));
            slot->port = port;
            slot->type = 1;
            g_padCount++;
            g_padMask |= 1u << i;
            return i;
        }
    }
    return -1;
}
