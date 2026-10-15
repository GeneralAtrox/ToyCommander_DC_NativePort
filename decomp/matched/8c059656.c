#include "tc_rt.h"

void fn_8c059656(s32 param_1)
{
    TcArgs args = {0};
    u32 r13;
    u32 r0;
    u32 r2;
    u32 r3;

    r13 = (u32)param_1;
    args.r[0] = r13;
    args.r[1] = 0x7000000au;
    r0 = tc_call(0x8c077ab2u, &args);
    if (r0 != 0u) {
        r3 = rd32(r13 + 0x28u);
        wr32(0x8cffe000u - 12u, r3);
        r2 = rd32(r13 + 0x24u);
        wr32(0x8cffe000u - 16u, r2);
        args.r[0] = r13;
        args.r[1] = 0x7000000au;
        args.r[2] = 0u;
        args.r[3] = 0u;
        args.s[0] = r2;
        args.s[1] = r3;
        tc_call(0x8c07cc22u, &args);
    }
}
