#include "tc_rt.h"

/* FAIL fixture: r14 is changed before the tail call; the original leaves it alone and 8c0553fc reads it. */
void fn_8c014d18(void)
{
    TcArgs args = {0};

    /* mov.l 0x8c014e48,r4 ; jmp @r3 (0x8c0553fc) ; nop */
    args.r[0] = 0x8c0fc51cu;
    sh4_set_r(14, sh4_r(14) + 4u);
    (void)tc_call(0x8c0553fcu, &args);
}
