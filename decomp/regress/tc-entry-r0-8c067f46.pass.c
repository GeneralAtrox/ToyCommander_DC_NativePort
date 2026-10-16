#include "tc_rt.h"

/* Original (an SHC runtime helper): rts; sub r3,r0 (delay slot). Its inputs are r0 and r3, the result is in r0. */
s32 fn_8c067f46(u32 param_r0, u32 param_r3)
{
    return (s32)(param_r0 - param_r3);
}
