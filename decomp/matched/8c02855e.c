#include "tc_rt.h"

void fn_8c02855e(void)
{
    TcArgs args = {0};

    /* mov.l 0x8c02864c,r4 ; r4 = 0x8c0fc55c */
    args.r[0] = 0x8c0fc55cu;

    /* mov.l 0x8c028648,r3 ; jmp @r3 : tail call to 0x8c0553fc (result passes through r0) */
    (void)tc_call(0x8c0553fcu, &args);
}
