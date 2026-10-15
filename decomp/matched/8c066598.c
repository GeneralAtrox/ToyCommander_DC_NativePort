#include "tc_rt.h"

u32 fn_8c066598(u32 param_1)
{
    u32 ret = 0;
    if (param_1 != 0) {
        u32 r5 = rd32(param_1 + 4);
        u32 r12 = rd32(param_1 + 8);
        TcArgs args = {0};
        args.r[0] = rd32(param_1);
        args.r[1] = r5;
        ret = tc_call(0x8c066518, &args);
        wr32(param_1 + 8, ret);
        wr32(param_1 + 12, ret & (ret ^ r12));
        wr32(param_1 + 16, (ret ^ r12) & r12);
    }
    return ret;
}
