#include "tc_rt.h"

u32 fn_8c01e2e6(u32 param_1)
{
    TcArgs args = {0};
    u32 frame = 0x8cffe000u - 0x1cu; /* r15 after the prologue: entry r15 minus r13, PR and the 0x14 local frame */
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;

    args.r[0] = param_1;
    a = tc_call(0x8c01ca2cu, &args);
    wr32(frame, a);
    b = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0x4u, b);
    c = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0x8u, c);
    d = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0xcu, d);
    e = tc_call(0x8c01ca2cu, &args);
    wr32(frame + 0x10u, e);
    f = tc_call(0x8c01ca2cu, &args);
    wr32(frame - 0x4u, f);
    wr32(frame - 0x8u, e);

    args.r[0] = a;
    args.r[1] = b;
    args.r[2] = c;
    args.r[3] = d;
    args.s[0] = e;
    args.s[1] = f;
    (void)tc_call(0x8c023234u, &args);
    return 0;
}
