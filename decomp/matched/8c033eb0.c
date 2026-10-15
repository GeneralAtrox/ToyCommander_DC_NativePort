#include "tc_rt.h"

u32 fn_8c033eb0(u32 param_1, u32 param_2)
{
    u32 r5 = param_2;

    r5 = r5 + 0x8;
    wr32(param_2, param_1);
    wr32(r5, param_1);
    r5 = r5 - 0x4;
    wr32(r5, param_1);
    return param_2;
}
