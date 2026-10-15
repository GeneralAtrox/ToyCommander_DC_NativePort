#include "tc_rt.h"

void fn_8c025b54(s32 param_2, s32 param_3, s32 param_4, s32 param_5, s32 param_6, f32 param_fr4)
{
    u32 sp;
    u32 fn;
    TcArgs args = {0};

    sp = 0x8cffe000u - 0x14u;
    wr32(sp + 0x10u, (u32)param_2);
    wr32(sp + 0x0u, (u32)param_3);
    wr32(sp + 0x4u, (u32)param_4);
    wr32(sp + 0x8u, (u32)param_5);
    wrf32(sp + 0xcu, param_fr4);

    args.r[0] = rd32(0x8c0d35dcu + (((u32)param_2) << 2));
    args.r[1] = (u32)param_3;
    args.r[2] = (u32)param_4;
    args.r[3] = (u32)param_5;
    args.fr[0] = (f32)param_3;
    args.fr[1] = (f32)param_4;
    args.fr[2] = (f32)param_5;
    args.fr[3] = (f32)param_6;
    args.fr[4] = param_fr4;

    fn = 0x8c047f20u;
    (void)tc_call(fn, &args);
}
