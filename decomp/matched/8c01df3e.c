#include "tc_rt.h"

u32 fn_8c01df3e(u32 param_1)
{
    TcArgs args = { 0 };
    /* r15 after the prologue (add #-0x18 on top of the two pushes) */
    u32 sp = 0x8cffe000u - 0x20u;
    u32 c1, c2, c3, c4, c7;
    f32 f5, f6;

    args.r[0] = param_1;

    c1 = tc_call(0x8c01ca2c, &args);
    wr32(sp + 0x00, c1);
    c2 = tc_call(0x8c01ca2c, &args);
    wr32(sp + 0x04, c2);
    c3 = tc_call(0x8c01ca2c, &args);
    wr32(sp + 0x08, c3);
    c4 = tc_call(0x8c01ca2c, &args);
    wr32(sp + 0x0c, c4);
    f5 = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 0x10, f5);
    f6 = tc_callf(0x8c01c0e8, &args);
    wrf32(sp + 0x14, f6);
    c7 = tc_call(0x8c01ca2c, &args);
    wr32(sp - 0x04, c7);   /* mov.l r0,@-r15 */

    /* r4..r7, fr4, fr5 and the stack argument s0 (@(0,r15) = sp - 4) as loaded before the jsr */
    args.r[0] = c1;
    args.r[1] = c2;
    args.r[2] = c3;
    args.r[3] = c4;
    args.fr[0] = f5;
    args.fr[1] = f6;
    args.s[0] = c7;
    (void)tc_call(0x8c022bdc, &args);

    return 0;
}
