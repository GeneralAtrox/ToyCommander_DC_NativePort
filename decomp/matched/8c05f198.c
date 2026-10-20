#include "tc_rt.h"

u32 fn_8c05f198(u32 param_1, u32 param_2)
{
    /* Original: add #-0x8,r15 ; mov.l r4,@(4,r15) ; mov.l r5,@r15 ;
       mov.l @r15,r4 ; mov.l @(4,r15),r5 ; bra 0x8c05f40c ; add #0x8,r15
       Entry r15 = 0x8cffe000, so the spill slots are 0x8cffdff8 (+0) and 0x8cffdffc (+4). */
    u32 frame = 0x8cffdff8u;
    u32 r4;
    u32 r5;
    TcArgs args = { 0 };

    wr32(frame + 4u, param_1);
    wr32(frame, param_2);
    r4 = rd32(frame);
    r5 = rd32(frame + 4u);

    args.r[0] = r4;
    args.r[1] = r5;
    return tc_call(0x8c05f40cu, &args);
}
