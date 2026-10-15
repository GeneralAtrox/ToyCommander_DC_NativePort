#include "tc_rt.h"

void fn_8c076daa(s32 param_1, u32 param_2)
{
    if (param_1 != 0) {
        wr32((u32)param_1 + 8u, param_2);
    }
}
