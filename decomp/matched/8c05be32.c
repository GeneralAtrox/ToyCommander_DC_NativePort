#include "tc_rt.h"

void fn_8c05be32(s32 param_1, s32 param_2, u32 param_3)
{
    u32 r13 = 0;
    TcArgs args = {0};

    do {
        args.r[0] = (u32)param_1 + r13;
        args.r[1] = (u32)param_2 + r13;
        args.r[2] = param_3;
        tc_call(0x8c054958u, &args);

        r13 += 12;
        args.r[0] = (u32)param_1 + r13;
        args.r[1] = (u32)param_2 + r13;
        args.r[2] = param_3;
        tc_call(0x8c054958u, &args);

        r13 += 12;
    } while (r13 < 192u);
}
