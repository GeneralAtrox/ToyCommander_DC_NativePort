#include "tc_rt.h"

void fn_8c040bee(void)
{
    TcArgs args;
    u32 i;

    /* mov.l 0x8c040cdc,r3 ; r3 = 0x8c03d84c
       mov.l 0x8c040ce4,r1 ; r1 = 0x8c0a6018
       jmp @r3
       _mov.l @r1,r4       ; r4 = *(u32 *)0x8c0a6018 (delay slot, before the jump) */
    args.r[0] = rd32(0x8c0a6018u);
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    for (i = 0; i < 8; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        args.rlo[i] = 0;
    }

    /* tail call: jmp to 0x8c03d84c; its r0 is this function's r0, and fn_8c040bee is void */
    (void)tc_call(0x8c03d84cu, &args);
}
