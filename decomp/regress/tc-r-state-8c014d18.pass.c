#include "tc_rt.h"

void fn_8c014d18(void)
{
    TcArgs args = {0};

    /* mov.l 0x8c014e48,r4 ; jmp @r3 (0x8c0553fc) ; nop */
    args.r[0] = 0x8c0fc51cu;
    (void)tc_call(0x8c0553fcu, &args);
}
