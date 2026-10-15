#include "tc_rt.h"

u32 fn_8c04e74a(u32 param_1, u32 param_r4)
{
    /* The original spills param_1 to the stack (bsr delay slot) and reloads it as r4 for the
     * efa8 call. Only that value is used here; stack slots are not guest globals. */
    TcArgs args = { { param_r4, 0, 0, 0 }, { 0 } };
    u32 r13 = tc_call(0x8c04e55a, &args);
    u32 g;

    if (r13 == 0) {
        return 0;
    }

    g = rd32(0x8c0fc0bc);
    args.r[0] = param_1;
    args.r[1] = r13;
    args.r[2] = g;
    tc_call(0x8c04efa8, &args);

    args.r[0] = r13;
    tc_call(0x8c04f102, &args);

    return rd32(0x8c0fc0bc);
}
