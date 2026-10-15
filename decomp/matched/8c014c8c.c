#include "tc_rt.h"

u32 fn_8c014c8c(u32 param_1, u32 param_2, u32 param_3)
{
    /* fmov.s fr4,@r4 and fmov.s fr5,@r5 store the raw 32-bit register
       contents, which are param_1 and param_2 (see context.md). */
    wr32(param_3, param_1);
    wr32(param_3 + 4, param_2);
    return param_3;
}
