#include "tc_rt.h"

void fn_8c01ee98(s32 param_1, u32 param_r5)
{
    TcArgs args = {0};
    u32 r4;
    u32 obj;
    u32 r2;
    u32 r3;

    r4 = (u32)param_1;
    if (param_1 == -1) {
        r4 = rd32(0x8c0a72bc);
    }
    obj = rd32(rd32(0x8c0c78a0) + 456);
    obj = rd32(obj + ((r4 - 1) << 2));
    r2 = rd32(obj + 264);
    wr32(0x8cffdff4, r2);
    r3 = rd32(rd32(obj + 256));
    if ((s32)r3 >= 2) {
        args.r[0] = r2;
        args.r[1] = param_r5;
        (void)tc_call(0x8c062cec, &args);
        r2 = rd32(obj + 0x68) | 0x10;
        wr32(obj + 0x68, r2);
        r3 = rd32(obj + 0x64);
        if ((r3 & 0x10) == 0) {
            args.r[0] = obj + 164;
            (void)tc_call(0x8c04472a, &args);
        }
    }
}
