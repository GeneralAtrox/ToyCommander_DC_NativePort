#include "tc_rt.h"

u32 fn_8c039976(u32 param_1)
{
    wr32(param_1, 0);
    wr32(param_1 + 4, 0);
    return param_1 + 8;
}
