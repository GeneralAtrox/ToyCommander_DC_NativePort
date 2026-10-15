#include "tc_rt.h"

void fn_8c0382e8(void)
{
    TcArgs args = {0};

    /* r14 is runtime state the callee reads; the original leaves it unchanged */
    sh4_set_r(14, sh4_r(14));
    /* jmp @r3 to 8c030cf4: tail call, no stack arguments, no r4-r7 set by the original */
    tc_call(0x8c030cf4u, &args);
}
