#include "tc_rt.h"

u32 fn_8c034ad0(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r2;

    wr32(param_1, param_3);
    wr32(param_2, 0);
    r2 = rd32(param_4);
    r2 = r2 + 1;
    wr32(param_4, r2);
    return param_2;
}
