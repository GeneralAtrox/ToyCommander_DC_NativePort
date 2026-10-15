#include "tc_rt.h"

void fn_8c0552a0(s32 param_1, u32 param_r5)
{
    TcArgs args = { 0 };
    u32 base = (u32)param_1;
    u8 v;

    args.r[0] = (u32)param_1;
    args.r[1] = param_r5;
    tc_call(0x8c05514c, &args);

    v = rd8(base + 0x7);
    v = (u8)(v | 0x4);
    wr8(base + 0x7, v);

    v = rd8(base + 0xa);
    v = (u8)(v | 0x10);
    wr8(base + 0xa, v);

    v = rd8(base + 0xa);
    v = (u8)(v & 0xf7);
    wr8(base + 0xa, v);
}
