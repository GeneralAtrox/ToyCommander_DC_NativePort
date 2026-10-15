#include "tc_rt.h"

u32 fn_8c05d362(s32 param_1)
{
    TcArgs args = {{0}, {0}};
    u32 flag = rd32((u32)param_1 + 0x34u);

    if (flag == 0) {
        return 0;
    }
    args.r[0] = (u32)param_1;
    (void)tc_call(0x8c05d1c6u, &args);
    args.r[0] = (u32)param_1;
    (void)tc_call(0x8c05cdf8u, &args);
    return 1;
}
