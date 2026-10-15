#include "tc_rt.h"

void fn_8c01c0e8(u32 param_1)
{
    TcArgs args = {0};
    u32 r1;
    u32 r2;
    u32 r3;
    u16 raw;
    s32 sv;
    u32 target;
    u32 i;

    r2 = (rd32(param_1) + 1U) & 0xfffffffeU;
    wr32(0x8cffdffcU, r2);
    wr32(param_1, r2);
    raw = rd16(r2);
    wr16(0x8cffdffcU, raw);
    sv = (s32)(s16)raw;
    r3 = rd32(param_1);
    wr32(param_1, r3 + 2U);
    wr32(0x8cffdffcU, (u32)sv);
    r1 = ((u32)sv + 0xffffff5dU) << 2;
    target = rd32(0x8c0a5598U + r1);

    args.r[0] = param_1;
    args.r[1] = param_1;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(0x8cffe000U + 4U * i);
    }
    (void)tc_call(target, &args);
}
