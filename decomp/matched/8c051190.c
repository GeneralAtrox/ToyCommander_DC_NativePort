#include "tc_rt.h"

void fn_8c051190(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    wr32(param_4, 0);
    wr32(param_4 + 4, param_1);
    wr32(param_4 + 8, param_2);
    wr32(param_4 + 12, param_3);
}
