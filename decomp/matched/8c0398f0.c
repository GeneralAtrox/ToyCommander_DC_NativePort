#include "tc_rt.h"

s32 fn_8c0398f0(s32 param_1, s32 param_2)
{
    u32 r13 = (u32)param_1;
    s32 r12 = param_2;
    TcArgs args = {{0, 0, 0, 0}, {0}};

    if (r12 > 0) {
        do {
            args.r[0] = r13;
            args.r[1] = 0;
            args.r[2] = 0;
            args.r[3] = 0;
            tc_call(0x8c014a9au, &args);
            r12 = r12 - 1;
            wr32(r13 + 0x14, 0);
            wr32(r13 + 0x18, 0);
            r13 = r13 + 0x1c;
        } while (r12 > 0);
    }
    return (s32)r13;
}
