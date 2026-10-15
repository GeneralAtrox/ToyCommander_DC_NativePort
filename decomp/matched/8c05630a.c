#include "tc_rt.h"

u32 fn_8c05630a(u32 param_1, s32 param_2)
{
    u32 r2;
    u32 r3;
    u32 r7;
    TcArgs args = {0};

    r3 = rd32(param_1);
    r7 = (r3 != 0) ? 1 : 0;

    r2 = rd32(0x8c0fce00);
    if (r2 == 0) {
        if (r7 != 0) {
            args.r[0] = param_1;
            args.r[1] = (u32)param_2;
            args.r[2] = param_1;
            args.r[3] = r7;
            return tc_call(0x8c04f7b0, &args);
        }
        return 0xffffffff;
    }

    if (r7 != 0) {
        return 0xffffffff;
    }
    r3 = rd32(param_1 + 4);
    if (r3 == (u32)param_2) {
        return 0;
    }
    return 0xffffffff;
}
