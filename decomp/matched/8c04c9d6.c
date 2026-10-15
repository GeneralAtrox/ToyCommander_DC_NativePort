#include "tc_rt.h"

u32 fn_8c04c9d6(u32 param_1, u32 param_2)
{
    u32 r15 = 0x8cffe000u;
    u32 r13;
    u32 r3;
    TcArgs args = {0};

    /* mov.l r13,@-r15 ; sts.l PR,@-r15 (entry r13/PR values are not visible here) */
    r15 -= 4u;
    r15 -= 4u;
    /* mov.w #-776,r0 ; add r0,r15 */
    r15 += 0xfffffcf8u;
    r3 = r15;
    wr32(r15, param_2);
    r3 += 4u;
    r13 = param_1;
    r15 -= 4u;
    wr32(r15, r3);

    args.r[0] = r13;
    args.r[1] = r15 + 0x308u;
    args.r[2] = r15 + 0x208u;
    args.r[3] = r15 + 0x108u;
    args.s[0] = r3;
    tc_call(0x8c04cc28u, &args);

    r15 += 4u;
    if (rd8(r15 + 4u) == 0) {
        r3 = rd32(r15);
        r15 -= 4u;
        wr32(r15, r3);

        args.r[0] = r13;
        args.r[1] = r15 + 0x308u;
        args.r[2] = r15 + 0x208u;
        args.r[3] = r15 + 0x108u;
        args.s[0] = r3;
        tc_call(0x8c04ce18u, &args);

        r15 += 4u;
    }

    /* LAB_8c04ca16: r0 = r13 is the return value; the epilogue only restores
       PR and r13 from the frame, which has no observable effect. */
    return r13;
}
