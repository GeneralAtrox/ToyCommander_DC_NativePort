#include "game.h"

/* Runs one update pass over a state block: syncs the word at 0x1044 from 0x18, makes sure the block is
 * ready (resetting once if needed), then runs the processing stages. Returns 0, or -1 on failure. */
u32 fn_8c09c38c(s32 param_1, u32 param_2)
{
    u8 *state = (u8 *)(uintptr_t)(u32)param_1;

    *(u32 *)(state + 0x1044) = *(u32 *)(state + 0x18);

    if (fn_8c09b3fe(param_1) != 0u) {
        if (fn_8c09c114(param_1) != 0u) {
            return 0xffffffffu;
        }
        if (fn_8c09b3fe(param_1) != 0u) {
            return 0xffffffffu;
        }
    }

    if (fn_8c09b756(param_1) == 0xfffffffeu) {
        return 0xffffffffu;
    }

    fn_8c09b9b4(param_1);
    fn_8c09b8e8(param_1);
    fn_8c09ba54(param_1, (s32)param_2);
    fn_8c09bfb6(param_1);

    if (state[0x1110] < 4u) {
        if (fn_8c09c114(param_1) != 0u) {
            return 0xffffffffu;
        }
    }

    fn_8c09c188(param_1, (s32)param_2);
    return 0u;
}
