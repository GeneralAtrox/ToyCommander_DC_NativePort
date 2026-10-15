#include "tc_rt.h"

void fn_8c0233f0(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_r4)
{
    TcArgs args;
    u32 r13;
    u32 r0;

    r13 = 0x8c0cabac;

    args.r[0] = param_r4;
    args.r[1] = r13;
    args.r[2] = param_2;
    args.r[3] = param_3;
    r0 = tc_call(0x8c0225ee, &args);
    if (r0 == 0) {
        return;
    }

    args.r[0] = param_1;
    args.r[1] = r13 + 0x4;
    r0 = tc_call(0x8c0225ee, &args);
    if (r0 == 0) {
        return;
    }

    args.r[0] = param_2;
    args.r[1] = r13 + 0x8;
    r0 = tc_call(0x8c0225ee, &args);
    if (r0 == 0) {
        return;
    }

    args.r[0] = param_3;
    r0 = tc_call(0x8c040fae, &args);
    wr32(0x8c0a5ab4, r0);

    args.r[0] = param_4;
    r0 = tc_call(0x8c040fae, &args);
    wr32(0x8c0a5ab8, r0);
}
