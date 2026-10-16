#include "tc_rt.h"

u32 fn_8c05d524(u32 param_1, u32 param_2)
{
    wr32(param_2, param_1);
    wr32(param_2 + 12, param_1);
    wr32(param_2 + 4, param_1);
    return param_2;
}
