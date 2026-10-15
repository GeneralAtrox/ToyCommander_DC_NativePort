#include "tc_rt.h"

static f32 bits_to_f32(u32 bits)
{
    union {
        u32 u;
        f32 f;
    } c;

    c.u = bits;
    return c.f;
}

void fn_8c0343b4(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 base;
    u32 v;
    u32 w;

    wr8(param_3, 2);
    wr8(param_3 + 1, 0);
    wr16(param_3 + 2, 0);

    base = param_3 + 4;

    v = rd32(param_4);
    w = rd32(param_4 + 4);
    wr32(base + 0x10, v);
    wr32(base + 0x14, w);
    v = rd32(param_4 + 8);
    wr32(base + 0x18, v);

    w = rd32(param_5 + 4);
    v = rd32(param_5);
    wr32(base + 0x1c, v);
    wr32(base + 0x20, w);
    v = rd32(param_5 + 8);
    wr32(base + 0x24, v);

    wrf32(base + 0x28, bits_to_f32(param_1));
    wrf32(base + 0x2c, bits_to_f32(param_2));

    args.r[0] = base;
    args.r[1] = param_4;
    args.r[2] = param_5;
    args.r[3] = 0;
    args.fr[0] = bits_to_f32(param_1);
    args.fr[1] = bits_to_f32(param_2);

    tc_call(0x8c05ffb4u, &args);
}
