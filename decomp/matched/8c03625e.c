#include "tc_rt.h"

u32 fn_8c03625e(s32 param_1)
{
    u32 r13 = (u32)param_1;
    TcArgs args = {{0}, {0}};
    u32 target;

    if ((rd32(r13 + 100) & 2) == 0) {
        return 1;
    }
    if (rd32(0x8c0a5ac4) != 0) {
        return 0;
    }
    target = rd32(r13 + 252);
    args.r[0] = r13 + 164;
    (void)tc_call(target, &args);
    wr32(r13 + 276, 0);
    wr32(r13 + 280, 0);
    return 0;
}
