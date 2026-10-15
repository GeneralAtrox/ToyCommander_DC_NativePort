#include "tc_rt.h"

/* Arguments for a callee that takes only r4 (and fr8 when needed): everything else zero. */
static TcArgs args_r4(u32 r4)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    a.r[0] = r4;
    return a;
}

void fn_8c0367da(u32 param_1, f32 param_fr8)
{
    TcArgs a;

    /* bsr 0x8c03625e: r0 is the test result */
    a = args_r4(param_1);
    if (tc_call(0x8c03625eu, &a) != 0) {
        a = args_r4(param_1);
        tc_call(0x8c035824u, &a);
        a = args_r4(param_1);
        tc_call(0x8c035bb8u, &a);
        a = args_r4(param_1);
        tc_call(0x8c0360ceu, &a);
        a = args_r4(param_1);
        tc_call(0x8c0361c8u, &a);
        a = args_r4(param_1);
        tc_call(0x8c01072cu, &a);
        a = args_r4(param_1);
        tc_call(0x8c01a49cu, &a);
        a = args_r4(param_1);
        a.fr[4] = param_fr8;
        tc_call(0x8c03a2f6u, &a);
        a = args_r4(param_1);
        tc_call(0x8c03a134u, &a);
        a = args_r4(param_1);
        tc_call(0x8c046402u, &a);
        a = args_r4(param_1);
        tc_call(0x8c036226u, &a);
        a = args_r4(param_1);
        tc_call(0x8c01a4ceu, &a);
        a = args_r4(param_1);
        tc_call(0x8c0362c4u, &a);
        /* tail call: bra 0x8c036670 */
        a = args_r4(param_1);
        tc_call(0x8c036670u, &a);
    }
}
