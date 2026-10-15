#include "game.h"

/* Frees one pad slot: clears its record, drops it from the pad count and from the in-use mask.
 * Indices outside 0..PAD_SLOT_COUNT-1 are ignored. */
void Pad_FreeSlot(s32 index)
{
    if (index < 0 || index >= PAD_SLOT_COUNT) {
        return;
    }

    Mem_Zero(&g_pads[index], sizeof(PadSlot));
    g_padCount--;
    g_padMask &= ~(1u << index);
}
