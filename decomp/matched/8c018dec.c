#include "tc_rt.h"

u32 fn_8c018dec(s32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 slot;
    u32 result;

    if (param_1 < 0 || param_1 >= 2) {
        return 0;
    }

    slot = 0x8c0c6f9cu + (u32)param_1 * 540u;

    args.r[0] = param_2;
    result = tc_call(0x8c055038u, &args);
    wr32(slot + 4u, result);

    args.r[0] = slot;
    (void)tc_call(0x8c052218u, &args);
    return 1;
}
