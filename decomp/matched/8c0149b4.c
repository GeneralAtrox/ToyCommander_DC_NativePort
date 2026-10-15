#include "tc_rt.h"

u32 fn_8c0149b4(s32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 out[2] = {0, 0};
    u32 r0;

    args.r[0] = rd32((u32)param_1 + 4u);
    r0 = tc_call(0x8c067f80u, &args);
    if ((s32)r0 < 1000) {
        return 0;
    }

    args.r[0] = rd32((u32)param_1 + 4u);
    args.r[1] = 1000u;
    args.s[0] = 0x8cffdfecu;
    tc_call(0x8c06808cu, &args);
    wr32((u32)param_1 + 4u, out[1]);
    return out[0];
}
