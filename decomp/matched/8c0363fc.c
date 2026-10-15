#include "tc_rt.h"

void fn_8c0363fc(s32 param_2)
{
    u32 r13 = (u32)param_2;
    u32 saved_r3 = rd32(r13 + 0x108);
    u32 r2 = rd32(r13 + 0x10c);
    TcArgs args;
    f32 fr0;
    u32 r5;

    args.r[0] = r2 + 0x174;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.fr[1] = 0.0f;
    args.fr[2] = 0.0f;
    args.fr[3] = 0.0f;
    args.fr[4] = 0.0f;
    args.fr[5] = 0.0f;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    fr0 = tc_callf(0x8c01491e, &args);

    r5 = rd32(r13 + 0x64) & 0x8000;

    args.r[0] = saved_r3;
    args.r[1] = r5;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = fr0;
    tc_call(0x8c01aa72, &args);

    args.r[0] = r13;
    tc_call(0x8c0362ee, &args);
}
