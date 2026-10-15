#include "tc_rt.h"

void fn_8c028556(void)
{
    /* 8c028556: mov.l 0x8c028648,r3  -> r3 = 0x8c0553fc
     * 8c028558: mov.l 0x8c028644,r4  -> r4 = 0x8c0fc4dc
     * 8c02855a: jmp @r3              -> tail call to 0x8c0553fc */
    TcArgs args;
    args.r[0] = 0x8c0fc4dcu;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c0553fcu, &args);
}
