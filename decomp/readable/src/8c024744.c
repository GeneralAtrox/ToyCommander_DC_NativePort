#include "game.h"

/* Mode 0 claims a random free entry of g_randomSlotUsed (scanning on from a random start when it is taken) and
 * returns its index; once all entries are taken the table is cleared. Mode 1 hands out indices 0..9 in turn.
 * Any other mode returns mode - 2. */
s32 RandomSlot_Pick(s32 mode)
{
    if (mode == 0) {
        u32 slot = (u32)Shc_ModS32(RANDOM_SLOT_COUNT, rand());
        s32 usedCount = 0;
        s32 i;

        if (g_randomSlotUsed[slot] != 0) {
            do {
                slot = slot + 1;
                if ((s32)slot >= RANDOM_SLOT_COUNT) {
                    slot = 0;
                }
            } while (g_randomSlotUsed[slot] != 0);
        }
        g_randomSlotUsed[slot] = 1;

        for (i = 0; i < RANDOM_SLOT_COUNT; i++) {
            if (g_randomSlotUsed[i] != 0) {
                usedCount++;
            }
        }
        if (usedCount >= RANDOM_SLOT_COUNT) {
            Mem_Zero(g_randomSlotUsed, sizeof(g_randomSlotUsed));
        }
        return (s32)slot;
    }

    if (mode == 1) {
        u32 current = (u32)g_randomSlotNext;
        u32 next = current + 1;

        if ((s32)next >= RANDOM_SLOT_COUNT) {
            next = 0;
        }
        g_randomSlotNext = (s32)next;
        return (s32)current;
    }

    return (s32)((u32)mode - 2);
}
