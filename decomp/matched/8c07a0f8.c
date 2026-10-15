#include "tc_rt.h"

void fn_8c07a0f8(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_10, u32 param_11, u32 param_r4)
{
    TcArgs args = {0};
    TcArgs args2 = {0};
    u32 sp_base;
    u32 sp;
    u32 r13;

    /* r15 at entry is 0x8cffe000; after sts.l PR and add #-0xc, r15 = E-0x14. */
    sp_base = 0x8cffe000u - 0x14u;
    wr32(sp_base, param_1);
    wr32(sp_base + 0x4u, param_2);
    wr32(sp_base + 0x8u, param_3);

    /* mov.l r3,@-r15 : push param_5 as stack argument s0 of the first call. */
    sp = sp_base - 0x4u;
    wr32(sp, param_5);

    args.r[0] = param_r4;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = param_4;
    args.s[0] = param_5;
    args.s[1] = param_1;
    args.s[2] = param_2;
    args.s[3] = param_3;
    args.s[6] = param_4;
    args.s[7] = param_5;
    r13 = tc_call(0x8c07963cu, &args);

    wr32(r13 + 0x14u, param_6);

    args2.r[0] = r13;
    args2.r[1] = param_7;
    (void)tc_call(0x8c079824u, &args2);

    wr32(r13 + 0x1cu, param_1);
    wr32(r13 + 0x10u, 8u);
    wr32(r13 + 0x28u, param_8);
    wr32(r13 + 0x2cu, param_9);
    wr32(r13 + 0x38u, param_10);
    wr32(r13 + 0x40u, param_10);
    wr32(r13 + 0x3cu, param_11);
    wr32(r13 + 0x44u, param_11);
}
