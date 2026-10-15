#include "tc_rt.h"

u32 fn_8c0422dc(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    wr32(param_4 + 8, param_3);
    wr32(param_4 + 4, param_2);
    wr32(param_4, param_1);
    return param_4;
}
