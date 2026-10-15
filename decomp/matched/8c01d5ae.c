#include "tc_rt.h"

u32 fn_8c01d5ae(u32 param_1)
{
    TcArgs args = {0};
    u32 sp = 0x8cffdfec; /* r15 after the prologue: 0x8cffe000 - 4 (r13) - 4 (PR) - 0xc */
    u32 r6;

    /* bsr 0x8c01ca2c x4, each with r4 = param_1; results stored to the frame */
    args.r[0] = param_1;
    wr32(sp, tc_call(0x8c01ca2c, &args));
    args.r[0] = param_1;
    wr32(sp + 4, tc_call(0x8c01ca2c, &args));
    args.r[0] = param_1;
    wr32(sp + 8, tc_call(0x8c01ca2c, &args));
    args.r[0] = param_1;
    r6 = tc_call(0x8c01ca2c, &args);

    /* jsr 0x8c0223fc with r4 = [sp], r5 = [sp+4], r6 = last result, r7 = [sp+8] */
    args.r[0] = rd32(sp);
    args.r[1] = rd32(sp + 4);
    args.r[2] = r6;
    args.r[3] = rd32(sp + 8);
    (void)tc_call(0x8c0223fc, &args);

    return 0;
}
