#include "tc_rt.h"

s32 fn_8c06ebc4(s32 param_1, u32 param_r4)
{
    TcArgs args;
    u32 r0;

    /* sts.l PR,@-r15: push PR (entry return address; not exposed by the runtime) */
    wr32(0x8cffdffcu, 0u);

    /* tst r5,r5 / bt 0x8c06ebde */
    if (param_1 == 0) {
        return 0;
    }

    /* bsr 0x8c06e994 with r4 = param_r4, r5 = param_1 */
    args.r[0] = param_r4;
    args.r[1] = (u32)param_1;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    args.s[0] = 0u;
    args.s[1] = 0u;
    args.s[2] = 0u;
    args.s[3] = 0u;
    args.s[4] = 0u;
    args.s[5] = 0u;
    args.s[6] = 0u;
    args.s[7] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;

    r0 = tc_call(0x8c06e994u, &args);

    /* mov r0,r4 / tst r4,r4 / bt 0x8c06ebde */
    if (r0 == 0u) {
        return 0;
    }

    /* mov r4,r0 / add #0x10,r0 */
    return (s32)(r0 + 0x10u);
}
