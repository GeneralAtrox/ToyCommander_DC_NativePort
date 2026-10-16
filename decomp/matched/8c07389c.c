#include "tc_rt.h"

u32 fn_8c07389c(u32 param_1)
{
    TcArgs a = {{0}};

    /* add #-0x4,r15 ; mov.l r4,@r15 : spill param_1 to the stack slot at r15-4 */
    wr32(0x8cffdffc, param_1);

    /* mov r4,r5 ; mov.l 0x8c0a89bc,r4 ; mov #0,r6 ; jmp @r3 (0x8c06e9b0) */
    a.r[0] = 0x8c0a89bc;
    a.r[1] = param_1;
    a.r[2] = 0;
    a.r[3] = 0;
    return tc_call(0x8c06e9b0, &a);
}
