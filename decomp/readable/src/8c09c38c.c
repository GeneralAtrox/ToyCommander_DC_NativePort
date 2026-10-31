#include "game.h"

/* Runs one update pass over a state block: syncs the word at 0x1044 from 0x18, makes sure the block is
 * ready (resetting once if needed), then runs the processing stages. Returns 0, or -1 on failure. */
u32 Obj_UpdateState(void *state, u32 timeStep)
{
    s32 param_1 = (s32)(uintptr_t)state;
    u8 *state_local = (u8 *)(uintptr_t)(u32)param_1;

    *(u32 *)(state_local + 0x1044) = *(u32 *)(state_local + 0x18);

    if (Lib_MovieReadHeader((void *)(uintptr_t)param_1) != 0u) {
        if (Stream_InitContext((void *)(uintptr_t)param_1) != 0u) {
            return 0xffffffffu;
        }
        if (Lib_MovieReadHeader((void *)(uintptr_t)param_1) != 0u) {
            return 0xffffffffu;
        }
    }

    if (Lib_MovieReadBlockHeader((void *)(uintptr_t)param_1) == 0xfffffffeu) {
        return 0xffffffffu;
    }

    Lib_MovieLoadTables((void *)(uintptr_t)param_1);
    Lib_MovieReadQuantTables((void *)(uintptr_t)param_1);
    Stream_DecodeCommands((void *)(uintptr_t)param_1, (void *)(uintptr_t)((s32)timeStep));
    Lib_MovieReadCodeTable((void *)(uintptr_t)param_1);

    if (state_local[0x1110] < 4u) {
        if (Stream_InitContext((void *)(uintptr_t)param_1) != 0u) {
            return 0xffffffffu;
        }
    }

    Lib_MovieBeginPass((void *)(uintptr_t)param_1, (void *)(uintptr_t)((s32)timeStep));
    return 0u;
}
