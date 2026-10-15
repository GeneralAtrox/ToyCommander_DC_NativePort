#include "tc_rt.h"

u32 fn_8c03ffa8(u32 param_1, u32 param_r4)
{
    TcArgs args = {0};
    u32 r4 = param_r4;
    u32 r5 = param_1;

    /* sts.l PR,@-r15 / lds.l @r15+,PR at entry and exit: stack save/restore, not modelled. */
    if (rd32(0x8c0a72fc) == 2) {
        args.r[0] = r4;
        args.r[1] = r5;
        r5 = tc_call(0x8c03ff80, &args);
        return r5;
    }

    if (rd32(0x8c0a5b6c) != 0) {
        r5 = 0x8c0d5904;
        return r5;
    }

    r4 = rd32(0x8c0a72d4);
    if (r4 != 0) {
        r5 = r4;
    }
    return r5;
}
