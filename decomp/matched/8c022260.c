#include "tc_rt.h"

void fn_8c022260(s32 param_r4, s32 param_r5, f32 param_fr4)
{
    u32 sp = 0x8cffdfe0u;
    u32 r4;
    u32 g2;
    u32 tbl;
    u32 q1;
    u32 q2;
    u32 p1;
    u32 p2;
    u32 r12;
    u32 r13;
    u32 pa;
    u32 pb;
    f32 a0;
    f32 a1;
    f32 a2;
    f32 b0;
    f32 b1;
    f32 b2;
    f32 d0;
    f32 d1;
    f32 d2;
    f32 p;
    f32 c0;
    f32 c1;
    f32 c2;
    TcArgs args;

    wrf32(sp, param_fr4);
    if (param_r4 == 0) {
        return;
    }
    if (param_r5 == 0) {
        return;
    }
    if (!(param_fr4 > 0.0f)) {
        return;
    }

    r4 = (u32)param_r4;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    g2 = rd32(0x8c0c78a0u);
    tbl = rd32(g2 + 456u);
    q1 = rd32(tbl + ((r4 - 1u) << 2));
    p1 = rd32(q1 + 256u);
    if ((s32)rd32(p1) < 4) {
        return;
    }

    q2 = rd32(tbl + (((u32)param_r5 - 1u) << 2));
    p2 = rd32(q2 + 256u);
    if ((s32)rd32(p2) < 4) {
        return;
    }

    r12 = rd32(q2 + 264u);
    r13 = rd32(q1 + 264u);

    pa = r12 + 0x24u;
    pb = r13 + 0x24u;
    a0 = rdf32(pa);
    b0 = rdf32(pb);
    a1 = rdf32(pa + 4u);
    b1 = rdf32(pb + 4u);
    a2 = rdf32(pa + 8u);
    b2 = rdf32(pb + 8u);
    d0 = b0 - a0;
    d1 = b1 - a1;
    d2 = b2 - a2;

    wrf32(sp + 16u, d2);
    wrf32(sp + 12u, d1);
    wrf32(sp + 8u, d0);

    args.r[0] = sp + 8u;
    args.r[1] = sp + 8u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.fr[0] = a2;
    args.fr[1] = d2;
    args.fr[2] = a0;
    args.fr[3] = a1;
    args.fr[4] = d1;
    args.fr[5] = d0;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;
    (void)tc_call(0x8c0612f4u, &args);

    p = rdf32(sp);
    a0 = rdf32(pa);
    c0 = rdf32(sp + 8u);
    a1 = rdf32(pa + 4u);
    c1 = rdf32(sp + 12u);
    a2 = rdf32(pa + 8u);
    c2 = rdf32(sp + 16u);

    c0 = a0 + p * c0;
    c1 = a1 + p * c1;
    c2 = a2 + p * c2;

    wrf32(pb + 8u, c2);
    wrf32(pb + 4u, c1);
    wrf32(pb, c0);
}
