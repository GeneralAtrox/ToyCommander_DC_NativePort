#include "tc_rt.h"

void fn_8c054958(u32 param_2, u32 param_3, u32 param_4)
{
    /* r15 after `sts.l PR,@-r15` and `add #-0x38,r15` */
    u32 f = 0x8cffdfc4u;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f }, { 0u } };
    u32 b;
    u32 d;
    u32 m;
    u32 x;
    u32 y;
    f32 c;
    f32 dv;
    f32 s;
    f32 g1;
    f32 g2;
    f32 y1;
    f32 y0;
    f32 x1;
    f32 xp1;
    f32 xp2;
    f32 x1m;
    f32 y2;
    f32 x2;
    f32 yy;
    f32 t5;
    f32 z;

    wr32(f + 0x14u, param_2);
    wr32(f + 0x10u, param_3);
    wr32(f + 0xcu, param_4);
    wr32(f + 0x8u, 0u);

    args.r[0] = f + 0x28u;
    args.r[1] = rd32(f + 0x14u);
    args.r[2] = param_4;
    tc_call(0x8c061f60u, &args);

    args.r[0] = f + 0x18u;
    args.r[1] = rd32(f + 0x10u);
    args.r[2] = param_4;
    tc_call(0x8c061f60u, &args);

    b = rd32(f + 0x8u) >> 1;
    if ((s32)rd32(f + 0x34u) < 0) {
        b |= 4u;
    }
    wr32(f + 0x8u, b);
    d = b >> 1;
    if ((s32)rd32(f + 0x24u) < 0) {
        d |= 4u;
    }
    m = d >> 1;

    wrf32(f, rdf32(0x8c0fd600u));
    wrf32(f + 0x4u, rdf32(0x8c0fd5fcu));
    c = rdf32(0x8c054ad0u);

    if (m == 1u || m == 2u) {
        /* m == 1: x = frame+0x28 (r4/r6), y = frame+0x18 (r5). m == 2: the other way round. */
        if (m == 1u) {
            x = f + 0x28u;
            y = f + 0x18u;
        } else {
            x = f + 0x18u;
            y = f + 0x28u;
        }

        dv = rdf32(x) - rdf32(y);
        if ((dv < 0.0f ? -dv : dv) > c) {
            s = (rdf32(x) - rdf32(f + 0x4u)) / dv;
        } else {
            s = 1.0f;
        }

        g2 = rdf32(f + 0x4u);
        wrf32(x, g2);
        g1 = rdf32(f);
        wrf32(x + 0xcu, g1);

        y1 = rdf32(y + 0x4u);
        y0 = rdf32(y);
        x1 = y1 * y0;
        xp1 = rdf32(x + 0x4u);
        xp2 = rdf32(x + 0x8u);
        x1m = x1 - xp1;
        y2 = rdf32(y + 0x8u);
        x2 = y2 * y0;
        yy = xp1 + s * x1m;
        t5 = x2 - xp2;

        g1 = rdf32(f);
        wrf32(x + 0x4u, yy * g1);
        z = rdf32(x + 0x8u) + s * t5;
        wrf32(x + 0x8u, z * rdf32(f));
    } else if (m == 3u) {
        return;
    }

    args.r[0] = f + 0x28u;
    args.r[1] = f + 0x18u;
    args.r[2] = rd32(f + 0xcu);
    tc_call(0x8c054830u, &args);
}
