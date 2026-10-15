#include "tc_rt.h"

static TcArgs args_r4(u32 r4)
{
    TcArgs a = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    a.r[0] = r4;
    return a;
}

void fn_8c036790(u32 param_1)
{
    TcArgs a = args_r4(param_1);

    if (tc_call(0x8c03625e, &a) != 0) {
        tc_call(0x8c035824, &a);
        tc_call(0x8c01072c, &a);
        tc_call(0x8c01a49c, &a);
        tc_call(0x8c035bb8, &a);
        tc_call(0x8c0360ce, &a);
        tc_call(0x8c0361c8, &a);
        tc_call(0x8c046402, &a);
        tc_call(0x8c036226, &a);
        tc_call(0x8c01a4ce, &a);
        tc_call(0x8c036670, &a);
    }
}
