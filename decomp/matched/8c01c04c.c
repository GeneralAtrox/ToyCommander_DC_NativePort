#include "tc_rt.h"

f32 fn_8c01c04c(u32 param_r4)
{
    TcArgs args;
    u32 r0;

    /* sts.l PR,@-r15: PR is not exposed by tc_rt.h, so the saved slot value is not reproduced here. */
    wr32(0x8cffdffc, 0);

    /* bsr 0x8c01ca2c with r4 unchanged */
    args.r[0] = param_r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    r0 = tc_call(0x8c01ca2c, &args);

    /* mov r0,r4; jmp @r2 (0x8c01f3cc): tail call, r4 = r0 */
    args.r[0] = r0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    return tc_callf(0x8c01f3cc, &args);
    /* lds.l @r15+,PR is in the jmp delay slot; the saved PR is not otherwise observable. */
}
