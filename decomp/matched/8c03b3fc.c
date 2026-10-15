#include "tc_rt.h"

u32 fn_8c03b3fc(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 frame = 0x8cffdfd8u;
    u32 a = rd32(p + 0x10c);
    u32 b = rd32(p + 0x108);
    u32 c = rd32(a + 0x20c);
    u32 n;
    u32 pa;
    s32 cnt;

    if (c == 0) {
        return 0;
    }
    n = rd32(c + 0x8);
    if (n == 0) {
        return 0;
    }
    pa = rd32(c + 0xc);
    cnt = ((s32)n > 2) ? 2 : (s32)n;

    while (cnt > 0) {
        u32 q = rd32(pa + 0x8);
        u32 d;
        u32 e;
        u32 x;
        f32 b0;
        f32 b1;
        f32 b2;
        f32 x0;
        f32 x1;
        f32 x2;
        f32 s0;
        f32 s1;
        f32 s2;
        TcArgs args;

        if (q == 0xffffffffu) {
            return 0;
        }
        d = rd32(b + 0x34);
        e = rd32(d + 0x40);
        if (q >= e) {
            x = 0;
        } else {
            x = rd32(b + 0x44) + q * 0x30u;
        }
        if (x == 0) {
            return 0;
        }

        b0 = rdf32(b + 0x24);
        x0 = rdf32(x + 0x24);
        b1 = rdf32(b + 0x28);
        x1 = rdf32(x + 0x28);
        b2 = rdf32(b + 0x2c);
        x2 = rdf32(x + 0x2c);
        s0 = b0 + x0;
        s1 = b1 + x1;
        s2 = b2 + x2;
        wrf32(frame + 0x8, s2);
        wrf32(frame + 0x4, s1);
        wrf32(frame, s0);

        args.r[0] = p;
        args.r[1] = frame;
        if (tc_call(0x8c0471a0u, &args) == 0) {
            return 0;
        }
        pa = pa + 0xc;
        cnt = cnt - 1;
    }
    return 1;
}
