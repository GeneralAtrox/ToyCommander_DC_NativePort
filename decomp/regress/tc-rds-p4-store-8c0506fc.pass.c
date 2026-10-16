#include "game.h"

/* One test vector's param_2 points into the P4 operand-cache address array (0xF4000000..): the store through the
 * pointer faults, and the runtime (rd_p4.c) single-steps it and logs it as runtime/tc_p4.c logs wr32. */
u32 fn_8c0506fc(s32 param_1, s32 param_2, s32 param_3, u32 param_4)
{
    if (param_1 == 0 || param_2 == 0) {
        return 0;
    }
    *(u32 *)(uintptr_t)((u32)param_1 + 0x38u) = (u32)param_2;
    *(u32 *)(uintptr_t)((u32)param_2 + 0x4cu) = param_4;
    fn_8c06f172((u32)param_2, param_3, param_4);
    if (param_3 != 0) {
        (void)fn_8c05078c(param_1, param_4);
    }
    return 1;
}
