#include "tc_rt.h"

u32 fn_8c063da2(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    TcArgs ta = {0};
    u32 sp = 0x8cffdfbc;
    u32 a = param_r4;
    u32 b = param_r5;
    u32 c = param_r6;
    f32 f = param_fr4;
    f32 x;
    f32 cl;
    f32 y;
    f32 z;
    f32 c0;
    f32 inv;
    f32 t;
    f32 w1;
    f32 w2;
    f32 p;
    u32 r2;
    u32 r3;

    wr32(sp, c);

    ta.r[0] = b;
    ta.r[1] = c;
    x = tc_callf(0x8c06377a, &ta);

    cl = x;
    if (-1.0f > x) {
        cl = -1.0f;
    } else if (x > 1.0f) {
        cl = 1.0f;
    }

    ta.fr[0] = cl;
    y = tc_callf(0x8c067f90, &ta);

    ta.fr[0] = y;
    z = tc_callf(0x8c06824c, &ta);

    c0 = rdf32(0x8c063fd0);
    if (c0 > z) {
        r2 = rd32(b);
        r3 = rd32(b + 4);
        wr32(a, r2);
        wr32(a + 4, r3);
        r2 = rd32(b + 8);
        r3 = rd32(b + 12);
        wr32(a + 8, r2);
        wr32(a + 12, r3);
        return a;
    }

    inv = 1.0f / z;
    t = 1.0f - f;

    ta.fr[0] = t * y;
    w1 = tc_callf(0x8c06824c, &ta);
    p = w1 * inv;

    ta.fr[0] = f * y;
    w2 = tc_callf(0x8c06824c, &ta);
    w2 = w2 * inv;

    ta.r[0] = sp + 0x14;
    ta.r[1] = b;
    ta.fr[0] = p;
    tc_call(0x8c063aec, &ta);

    ta.r[0] = sp + 4;
    ta.r[1] = rd32(sp);
    ta.fr[0] = w2;
    tc_call(0x8c063aec, &ta);

    ta.r[0] = a;
    ta.r[1] = sp + 0x14;
    ta.r[2] = sp + 4;
    tc_call(0x8c063b16, &ta);

    return a;
}
