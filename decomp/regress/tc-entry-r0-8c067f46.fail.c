#include "tc_rt.h"

/* FAIL fixture: the operands of the subtraction are swapped. */
s32 fn_8c067f46(u32 param_r0, u32 param_r3)
{
    return (s32)(param_r3 - param_r0);
}
