#include "tc_rt.h"

void fn_8c060540(u32 param_1)
{
    TcArgs args = {0};
    u32 r13;
    u8 r0;

    /* add #4,r13 sits in the delay slot of bt/s, so it runs on every path */
    r13 = param_1 + 4;
    r0 = rd8(param_1);
    if (r0 == 0) {
        args.r[0] = r13;
        (void)tc_call(0x8c05ff8c, &args);
        return;
    }
    if (r0 == 2) {
        args.r[0] = r13;
        (void)tc_call(0x8c05ffb4, &args);
        return;
    }
    if (r0 == 3) {
        args.r[0] = r13;
        (void)tc_call(0x8c0600a8, &args);
        return;
    }
}
