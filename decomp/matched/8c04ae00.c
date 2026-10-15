#include "tc_rt.h"

u32 fn_8c04ae00(u32 param_r4)
{
    TcArgs args;
    u32 sp = 0x8cffdff4u;
    u32 r13;

    args.r[0] = param_r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    r13 = tc_call(0x8c04acc0u, &args);

    wr32(sp, 0);
    if (r13 == 0xffffffffu) {
        return 0;
    }

    args.r[0] = r13;
    args.r[1] = sp;
    args.r[2] = 0;
    args.r[3] = 0;
    (void)tc_call(0x8c068418u, &args);

    return rd32(sp);
}
