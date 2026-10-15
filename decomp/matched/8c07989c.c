#include "tc_rt.h"

void fn_8c07989c(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8, u32 param_9, u32 param_r4)
{
    TcArgs args = {0};
    u32 sp;
    u32 r13;

    /* r15 at entry is 0x8cffe000; the frame is 0x18 bytes below it. */
    sp = 0x8cffe000u;
    wr32(sp - 0x14u, param_1);
    wr32(sp - 0x10u, param_2);
    wr32(sp - 0xcu, param_3);
    wr32(sp - 0x18u, param_5);

    /* bsr 0x8c07963c: r4 = r4, r5 = param_2, r6 = param_3, r7 = param_4, s0 = param_5 */
    args.r[0] = param_r4;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = param_4;
    args.s[0] = param_5;
    r13 = tc_call(0x8c07963cu, &args);

    wr32(r13 + 0x14u, param_6);

    /* bsr 0x8c079824: r4 = r13, r5 = param_7 */
    args.r[0] = r13;
    args.r[1] = param_7;
    (void)tc_call(0x8c079824u, &args);

    wr32(r13 + 0x1cu, param_1);
    wr32(r13 + 0x10u, 2u);
    wr32(r13 + 0x38u, param_8);
    wr32(r13 + 0x40u, param_8);
    wr32(r13 + 0x3cu, param_9);
    wr32(r13 + 0x44u, param_9);
}
