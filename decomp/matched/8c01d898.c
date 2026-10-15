#include "tc_rt.h"

u32 fn_8c01d898(u32 param_1)
{
    TcArgs args = {0};
    u32 rA;
    u32 rB;

    /* sts.l PR,@-r15 / add #-8,r15 leave the frame at 0x8cffe000 - 12 */
    wr32(0x8cffe000u - 12u, param_1);

    args.r[0] = param_1;
    rA = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffe000u - 8u, rA);

    args.r[0] = rd32(0x8cffe000u - 12u);
    rB = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8c0a72bc);
    args.r[1] = rA;
    args.r[2] = rB;
    args.r[3] = 4;
    (void)tc_call(0x8c033b2c, &args);

    return 0;
}
