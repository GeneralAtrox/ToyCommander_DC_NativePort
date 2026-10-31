#include "game.h"

/* Movie audio slot table: clears all 8 slots when owner is 0, otherwise claims the first free slot
 * (stores the value and owner, then starts it with arg) and returns its index, or -1 if none is free. */
s32 Movie_AudioAcquireSlot(u32 slotValue, s32 owner, u32 startArg)
{
    /* Two 8-word tables follow the user count: slot values, then slot owners. */
    u32 *values = (u32 *)(&g_movieAudioUsers + 1);
    u32 *owners = (u32 *)(&g_movieAudioUsers + 9);
    u32 arg = startArg;
    u32 slot;

    if (owner == 0) {
        Lib_MemFill(values, 0u, 0x20u);
        Lib_MemFill(owners, 0u, 0x20u);
        return 0u;
    }

    for (slot = 0u; slot < 8u; slot++) {
        if (owners[slot] == 0u) {
            values[slot] = slotValue;
            owners[slot] = (u32)owner;
            Lib_MovieSetParam((s32)slot, arg);
            return slot;
        }
    }

    return 0xffffffffu;
}
