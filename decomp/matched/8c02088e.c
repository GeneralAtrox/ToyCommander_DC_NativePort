#include "tc_rt.h"

void fn_8c02088e(s32 param_1, s32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    TcArgs args;
    u32 result;

    if (param_1 != 0 && param_2 != 0) {
        args.r[0] = (u32)param_1;
        args.r[1] = (u32)param_2;
        args.r[2] = param_3;
        args.r[3] = param_4;
        result = tc_call(0x8c018bd0u, &args);

        args.r[0] = result + 0x24u;
        args.r[1] = (u32)param_2;
        args.r[2] = param_3;
        args.r[3] = param_4;
        /* param_5 is pushed to @(0,r15) before the jsr: the callee's 5th argument. */
        args.s[0] = param_5;
        tc_call(0x8c010f98u, &args);
    }
}
