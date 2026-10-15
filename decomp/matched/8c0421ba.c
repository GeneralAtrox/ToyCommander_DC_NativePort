#include "tc_rt.h"

u32 fn_8c0421ba(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, s32 param_6, u32 param_7)
{
    u32 base = (u32)param_1;
    u32 flags;
    u32 g;
    u32 x;
    u32 y;
    u32 z;
    u32 w;
    u32 v;
    u32 q;
    u32 diff;
    u32 t0;
    u32 t1;
    f32 num;
    f32 den;
    TcArgs args = {0};

    flags = rd32(base + 0x64);
    if ((flags & 0x2) != 0) {
        return 0;
    }
    if ((flags & 0x8000) == 0) {
        return 0;
    }

    g = rd32(0x8c0a7304u);
    if (g == 0) {
        wrf32(param_7, 1.0f);
    } else {
        wrf32(param_7, 0.0f);
    }

    args.r[0] = (u32)param_1;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = param_4;
    t0 = tc_call(0x8c041cd8u, &args);
    wr32(param_5, t0);

    /* copy 3 words from *(p1+0x108)+0x24.. to param_2 */
    x = rd32(base + 0x108);
    t0 = rd32(x + 0x24);
    t1 = rd32(x + 0x28);
    wr32(param_2, t0);
    wr32(param_2 + 4, t1);
    t0 = rd32(x + 0x2c);
    wr32(param_2 + 8, t0);

    /* copy 3 words from x+0xa8.. to param_3 */
    t0 = rd32(x + 0xa8);
    t1 = rd32(x + 0xac);
    wr32(param_3, t0);
    wr32(param_3 + 4, t1);
    t0 = rd32(x + 0xb0);
    wr32(param_3 + 8, t0);

    if (param_6 == 0) {
        return 1;
    }

    y = rd32(base + 0x10c);
    z = rd32(y + 0x20c);
    if (z == 0) {
        return 0;
    }
    if ((rd32(z + 0x48) & 0x10000) == 0) {
        return 0;
    }

    w = rd32(z + 0x8c);
    v = rd32(w + 4);
    q = rd32(y + 0x190);
    g = rd32(0x8c0a76c4u);
    diff = g - q;
    if ((s32)diff >= (s32)v) {
        wrf32(param_4, 1.0f);
    } else {
        num = (f32)(s32)diff;
        den = (f32)(s32)v;
        wrf32(param_4, num / den);
    }
    return 1;
}
