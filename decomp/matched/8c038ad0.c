#include "tc_rt.h"

u32 fn_8c038ad0(s32 param_1, s32 param_2)
{
    u32 a = (u32)param_1;
    u32 b = (u32)param_2;
    u32 sp = 0x8cffdfe8u;
    u32 idx;
    u32 p;
    f32 gx;
    f32 gy;
    f32 gz;
    f32 px;
    f32 py;
    f32 pz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d;
    TcArgs args;

    idx = rd32(a + 0x68u + b * 16u);
    p = idx * 12u + a + 4u;

    gx = rdf32(0x8c0fd5e0u);
    gy = rdf32(0x8c0fd5e4u);
    gz = rdf32(0x8c0fd5e8u);
    px = rdf32(p);
    py = rdf32(p + 4u);
    pz = rdf32(p + 8u);

    dx = gx - px;
    dy = gy - py;
    dz = gz - pz;

    wrf32(sp + 12u, dz);
    wrf32(sp + 8u, dy);
    wrf32(sp + 4u, dx);

    args.r[0] = b * 12u + a + 300u;
    args.r[1] = sp + 4u;
    args.r[2] = p + 8u;
    args.r[3] = sp + 4u;
    args.fr[0] = pz;
    args.fr[1] = dz;
    args.fr[2] = py;
    args.fr[3] = px;
    args.fr[4] = dy;
    args.fr[5] = dx;
    args.fr[6] = 0.0f;
    args.fr[7] = 0.0f;

    d = tc_callf(0x8c0612ccu, &args);

    return d > 0.0f ? 1u : 0u;
}
