#include "tc_rt.h"

void fn_8c036226(s32 param_1)
{
    u32 base = (u32)param_1;
    TcArgs args;
    u32 obj;

    obj = rd32(base + 0x108);
    if (rd32(obj + 0x34) == 0) {
        return;
    }
    if (rd32(base + 0x68) == 0) {
        return;
    }

    args.r[0] = base;
    args.r[1] = 1;
    args.r[2] = 0;
    args.r[3] = 0;
    tc_call(0x8c03579c, &args);

    if ((rd32(base + 0x64) & 0x10) != 0) {
        return;
    }

    args.r[0] = base + 0xa4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    (void)tc_call(0x8c04472a, &args);
}
