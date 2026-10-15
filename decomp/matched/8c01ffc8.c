#include "tc_rt.h"

void fn_8c01ffc8(u32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r5;

    if (param_2 != 0) {
        r3 = rd32(0x8c020024);
        r5 = (u32)param_2 + 0xffffffffu;
        r1 = (u32)(s32)(s16)rd16(0x8c020014);
        r5 = r5 << 2;
        r0 = rd32(r3);
        r0 = rd32(r0 + r1);
        r5 = rd32(r0 + r5);
        r0 = rd32(param_1);
        r0 = r0 | 8;
        wr32(param_1, r0);
        wr32(param_1 + 4, r5);
        return;
    }

    args.r[0] = param_1;
    args.r[1] = (u32)param_2;
    tc_call(0x8c01ff98, &args);
}
