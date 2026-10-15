#include "tc_rt.h"

u32 fn_8c011502(u32 param_1, u32 param_r4)
{
    u32 r2;
    u32 r6;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};

    r2 = rd32(param_1);
    r6 = rd32(param_1 + 4);
    args.r[0] = param_r4;
    args.r[1] = r2;
    args.r[2] = r6;
    (void)tc_call(0x8c0113b8, &args);
    return 1;
}
