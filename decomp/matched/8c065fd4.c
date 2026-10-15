#include "tc_rt.h"

void fn_8c065fd4(u32 param_1)
{
    TcArgs args = {0};
    u32 r15 = 0x8cffe000u;
    u32 i;

    wr32(r15 - 4u, param_1);
    args.r[0] = 0x8c0a84bcu;
    args.r[1] = param_1;
    args.r[2] = 0u;
    args.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(r15 + 4u * i);
    }
    (void)tc_call(0x8c06e9b0u, &args);
}
