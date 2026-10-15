#include "tc_rt.h"

void fn_8c04c024(u32 param_1, u32 param_2)
{
    TcArgs args = { { param_1, param_2, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };

    /* sts.l PR,@-r15 / add #-8,r15 / mov.l r4,@r15 / mov.l r5,@(4,r15) are
       stack-only spills of the caller's args; they are not reproduced here. */
    tc_call(0x8c06c090, &args);

    /* mov.l @r15,r4 / mov #0,r6 / mov.l @(4,r15),r5 reload the same values,
       then the tail jmp to 8c06ba24 passes them on unchanged. */
    tc_call(0x8c06ba24, &args);
}
