#include "tc_rt.h"

u32 fn_8c04c7c6(u32 param_1)
{
    /* The original spills r5 to the stack (mov.l r5,@r15 after add #-4,r15).
       The stack pointer is not an input here, so that dead spill is not modelled. */
    return param_1;
}
