#include "tc_rt.h"

void fn_8c039c0e(s32 param_r4, f32 param_fr4)
{
    TcArgs args;
    u32 p;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    u32 g;
    u32 v;
    u32 ret1;
    u32 ret2;

    p = (u32)param_r4;
    a = rd32(p + 0x10c);
    b = rd32(a + 0x20c);
    if (b == 0) {
        return;
    }
    c = rd32(b + 0x48);
    if ((c & 4) == 0) {
        return;
    }
    d = rd32(a + 0x210);
    v = rd32(b + 0x54);
    e = rd32(d + 0x2c);
    f = rd32(e);
    if (f != 0) {
        return;
    }
    g = rd32(p + 0x108);

    args.r[0] = rd32(v);
    args.r[1] = g;
    args.r[2] = b;
    args.r[3] = 0;
    args.fr[0] = param_fr4;
    ret1 = tc_call(0x8c040ff2u, &args);

    args.r[0] = ret1;
    args.r[1] = g + 0x24;
    args.r[2] = 0x8c042098u;
    args.r[3] = p;
    args.fr[0] = param_fr4;
    args.s[0] = 0;
    ret2 = tc_call(0x8c04ba3au, &args);

    wr32(e, ret2);
}
