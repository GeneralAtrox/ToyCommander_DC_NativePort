#include "tc_rt.h"

u32 fn_8c05f8d2(u32 param_1, u32 param_2)
{
    TcArgs args = {0};

    /* add #-0x8,r15; mov.l r4,@(0x4,r15); mov.l r5,@r15 */
    wr32(0x8cffdffc, param_1);
    wr32(0x8cffdff8, param_2);

    /* mov.l @r15,r4; mov.l @(0x4,r15),r5; bra; add #0x8,r15 (delay slot) */
    args.r[0] = param_2;
    args.r[1] = param_1;
    return tc_call(0x8c05f630, &args);
}
