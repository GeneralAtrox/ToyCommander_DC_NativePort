#include "tc_rt.h"

static void call_8c014a9a(u32 arg_r4, u32 arg_s0)
{
    TcArgs args = {0};

    args.r[0] = arg_r4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.s[0] = arg_s0;
    tc_call(0x8c014a9a, &args);
}

void fn_8c03d474(s32 param_1, s32 param_2)
{
    u32 base = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 x;

    if (rd32(rd32(p2 + 0x100)) == 10u) {
        wr32(base + 0x88, 1);
    } else if (rd32(rd32(p2 + 0x100)) == 0xbu) {
        x = rd32(p2 + 0x10c);
        call_8c014a9a(x + 0x2c0, x);
        wr32(base + 0x88, 2);
    } else if (rd32(rd32(p2 + 0x100)) == 0xcu) {
        x = rd32(p2 + 0x10c);
        call_8c014a9a(x + 0x2d4, x);
        wr32(base + 0x88, 3);
    }
}
