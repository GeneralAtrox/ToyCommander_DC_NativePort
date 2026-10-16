#include "tc_rt.h"

void fn_8c01ec40(s32 param_1, s32 param_2)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 callee_r0;
    u32 first_result;

    if (param_1 == 0 || param_2 == 0) {
        return;
    }

    args.r[0] = (u32)param_2;
    first_result = tc_call(0x8c040f5a, &args);
    if (first_result == 0) {
        return;
    }

    args.r[0] = (u32)param_1;
    args.s[0] = 0;
    args.s[1] = 0xffffffff;
    args.s[2] = 0;
    args.s[3] = 0;
    args.s[4] = (u32)param_2;
    args.s[5] = (u32)param_1;
    callee_r0 = tc_call(0x8c018bd0, &args);

    args.r[0] = first_result;
    args.r[1] = 0;
    args.r[2] = callee_r0;
    args.r[3] = 0;
    args.s[0] = 0xfffffffe;
    args.s[1] = 0;
    args.s[2] = 0;
    args.s[3] = (u32)param_2;
    args.s[4] = (u32)param_1;
    args.s[5] = 0;
    args.s[6] = 0;
    args.s[7] = 0;
    (void)tc_call(0x8c065df6, &args);
}
