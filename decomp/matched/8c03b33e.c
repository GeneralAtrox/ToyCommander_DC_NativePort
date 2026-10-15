#include "tc_rt.h"

u32 fn_8c03b33e(s32 param_1)
{
    u32 self = (u32)param_1;
    u32 sp = 0x8cffdfd8u;
    u32 c = rd32(self + 0x108);
    u32 obj = rd32(self + 0x10c);
    u32 d = rd32(obj + 0x20c);
    u32 e;
    s32 n;
    TcArgs args;

    if (d == 0) {
        return 0;
    }
    n = (s32)rd32(d + 8);
    if (n == 0) {
        return 0;
    }
    e = rd32(d + 0xc);

    while (n > 0) {
        u32 v;
        u32 f;
        u32 g;
        u32 p;
        u32 r;
        f32 fr9;
        f32 fr7;
        f32 fr8;
        f32 fr6;
        f32 fr5;
        f32 fr4;

        if (rd32(e + 8) == 0xffffffffu) {
            return 0;
        }
        f = rd32(c + 0x34);
        g = rd32(f + 0x40);
        v = rd32(e + 8);
        if (v >= g) {
            p = 0;
        } else {
            p = rd32(c + 0x44) + v * 0x30u;
        }
        if (p == 0) {
            return 0;
        }

        fr9 = rdf32(c + 0x24);
        fr7 = rdf32(p + 0x24);
        fr8 = rdf32(c + 0x28);
        fr6 = rdf32(p + 0x28);
        fr5 = rdf32(c + 0x2c);
        fr4 = rdf32(p + 0x2c);
        fr9 = fr9 + fr7;
        fr8 = fr8 + fr6;
        fr5 = fr5 + fr4;
        wrf32(sp + 8, fr5);
        wrf32(sp + 4, fr8);
        wrf32(sp, fr9);

        args.r[0] = self;
        args.r[1] = sp;
        r = tc_call(0x8c0471a0u, &args);
        if (r == 0) {
            return 0;
        }
        e += 0xc;
        n -= 1;
    }
    return 1;
}
