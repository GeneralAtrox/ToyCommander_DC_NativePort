#include "tc_rt.h"

u32 fn_8c01d272(u32 param_1)
{
    TcArgs args = { 0 };
    u32 ret;

    args.r[0] = rd32(param_1);
    ret = tc_call(0x8c01be76u, &args);
    wr32(param_1, ret);
    wr32(param_1, ret + rd32(ret));
    return 0;
}
