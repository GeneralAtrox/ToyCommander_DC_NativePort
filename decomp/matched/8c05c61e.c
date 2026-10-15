#include "tc_rt.h"

void fn_8c05c61e(u32 param_1)
{
    TcArgs args = {0};
    const u32 sp = 0x8cffe000;
    u32 i;

    /* mov.l r4,@-r15 pushes param_1 below the stack pointer; add #4,r15 pops it again before the jmp */
    wr32(sp - 4, param_1);

    /* jmp @r3 to 0x8c06eb6a with r4 = 0x8c0a7c10 and r5 = param_1 (tail call) */
    args.r[0] = 0x8c0a7c10;
    args.r[1] = param_1;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4 * i);
    }
    (void)tc_call(0x8c06eb6a, &args);
}
