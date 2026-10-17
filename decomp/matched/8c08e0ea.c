#include "tc_rt.h"

void fn_8c08e0ea(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 r0;
    u32 r3;
    u32 ret;

    if (param_1 == 0) {
        return;
    }
    if (rd32(param_1 + 0x18) == 0) {
        return;
    }
    wr32(param_1, param_2);
    wr32(param_1 + 0x8, param_3);
    wr32(param_1 + 0x2c, 1);
    wr32(param_1 + 0x4, 0);
    wr32(param_1 + 0x30, 0);
    r0 = rd16(param_1 + 0x40);
    if (r0 != 1) {
        return;
    }
    r3 = rd16(param_1 + 0x4e);
    r0 = rd16(param_1 + 0x42);
    r3 = r3 >> 3;
    r0 = r0 * r3;

    args.r[0] = param_1;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = 0;
    args.rlo[0] = r0;
    args.rlo[1] = param_3;
    args.rlo[2] = 0;
    args.rlo[3] = 0x8c067c64;
    ret = tc_call(0x8c067c64, &args);
    wr32(param_1 + 0x20, ret);
}
