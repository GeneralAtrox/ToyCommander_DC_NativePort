#include "tc_rt.h"

u32 fn_8c049fba(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 r13;

    /* the original's frame: param_1..param_3 spilled at r15+0..+8 (entry r15 = 0x8cffe000) */
    wr32(0x8cffdfec, param_1);
    wr32(0x8cffdff0, param_2);
    wr32(0x8cffdff4, param_3);

    args.r[0] = param_3;
    r13 = tc_call(0x8c04f0cc, &args);
    if (r13 != 0) {
        wr32(param_1, r13);
        wr32(param_2, r13);
        return 1;
    }
    return 0;
}
