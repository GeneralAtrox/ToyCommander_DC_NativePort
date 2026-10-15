#include "tc_rt.h"

void fn_8c02304e(u32 param_1)
{
    /* mov r4,r5; mov #0,r4; jmp @r3 (0x8c019e60). The push/pop of r4 on the
     * stack (mov.l r4,@-r15 / add #4,r15) is not reproduced: the stack pointer
     * is not visible through the runtime API. */
    TcArgs args = {{0, param_1, 0, 0}, {0}};
    (void)tc_call(0x8c019e60, &args);
    return;
}
