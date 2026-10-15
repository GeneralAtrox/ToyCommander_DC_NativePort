#include "tc_rt.h"

u32 fn_8c028536(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r5 = param_4;

    r5 = r5 + 0x8;
    wr32(r5, param_3);
    r5 = r5 - 0x4;
    wr32(r5, param_2);
    wr32(param_4, param_1);
    return param_4;
}
