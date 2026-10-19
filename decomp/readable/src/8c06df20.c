#include "game.h"

/* Movie audio slot table: clears all 8 slots when owner is 0, otherwise claims the first free slot
 * (stores the value and owner, then starts it with arg) and returns its index, or -1 if none is free. */
u32 fn_8c06df20(u32 param_1, s32 param_2, u32 param_3)
{
    /* Two 8-word tables follow the user count: slot values, then slot owners. */
    u32 *values = (u32 *)(&g_movieAudioUsers + 1);
    u32 *owners = (u32 *)(&g_movieAudioUsers + 9);
    u32 arg = param_3;
    u32 slot;

    if (param_2 == 0) {
        fn_8c08ed9a((u32)(uintptr_t)values, 0u, 0x20u);
        fn_8c08ed9a((u32)(uintptr_t)owners, 0u, 0x20u);
        return 0u;
    }

    for (slot = 0u; slot < 8u; slot++) {
        if (owners[slot] == 0u) {
            values[slot] = param_1;
            owners[slot] = (u32)param_2;
            fn_8c08df82((s32)slot, arg);
            return slot;
        }
    }

    return 0xffffffffu;
}
