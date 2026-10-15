#include "tc_rt.h"

static TcArgs make_args(u32 r4, u32 r5, u32 r6)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    return args;
}

u32 fn_8c040278(s32 param_r4, f32 param_fr4, f32 param_fr5)
{
    /* r15 at entry is 0x8cffe000. The original pushes 28 bytes of saved registers and
       reserves 60 bytes of locals, so the locals start at 0x8cffe000 - 88. */
    u32 sp = 0x8cffdfa8u;
    u32 r12 = (u32)param_r4;
    TcArgs args;
    u32 slot;
    u32 node;
    u32 link;
    u32 cur;
    u32 flags;
    u32 ret;
    f32 y;
    f32 f0;
    f32 e;
    f32 d;
    f32 sum;

    wrf32(sp + 8u, param_fr4);
    wrf32(sp + 0u, param_fr5);
    if (rd32(rd32(0x8c0c78a0u) + 560u) == 0u) {
        return 0u;
    }
    if (rd32(r12 + 132u) == 0u) {
        return 0u;
    }

    args = make_args(r12 + 12u, 0u, 0u);
    tc_call(0x8c060f04u, &args);
    args = make_args(r12 + 388u, 0u, 0u);
    tc_call(0x8c0610f6u, &args);
    args = make_args(sp + 32u, 0x8c0fd58cu, r12 + 316u);
    tc_call(0x8c063198u, &args);
    args = make_args(sp + 44u, sp + 32u, 0u);
    if (tc_call(0x8c061f60u, &args) == 0u) {
        return 0u;
    }

    slot = rd32(rd32(rd32(r12 + 132u) + 268u) + 292u);
    wr32(sp + 16u, slot);
    wr32(sp + 24u, 0u);
    wrf32(sp + 28u, rdf32(sp + 8u));
    wrf32(sp + 20u, rdf32(sp + 48u));
    wrf32(sp + 12u, rdf32(sp + 52u));
    y = rdf32(sp + 0u);
    wrf32(sp + 0u, y * y);

    node = rd32(rd32(0x8c0c78a0u) + 552u);
    while (node != 0u) {
        link = rd32(node + 268u);
        flags = rd32(node + 100u);
        for (;;) {
            if ((flags & 2u) != 0u) {
                break;
            }
            if ((flags & 4u) == 0u) {
                break;
            }
            cur = rd32(node + 264u);
            if (rd32(r12 + 132u) == node) {
                break;
            }
            if (rd32(link + 300u) == 0u) {
                break;
            }
            if (rd32(link + 292u) == rd32(sp + 16u)) {
                break;
            }
            args = make_args(sp + 32u, r12 + 304u, cur + 36u);
            tc_call(0x8c03d0e0u, &args);
            args = make_args(sp + 32u, 0u, 0u);
            f0 = tc_callf(0x8c0612e4u, &args);
            if (!(rdf32(sp + 0u) > f0)) {
                break;
            }
            args = make_args(sp + 32u, 0x8c0fd58cu, cur + 36u);
            tc_call(0x8c063198u, &args);
            args = make_args(sp + 44u, sp + 32u, 0u);
            if (tc_call(0x8c061f60u, &args) == 0u) {
                break;
            }
            e = rdf32(sp + 20u) - rdf32(sp + 48u);
            wrf32(sp + 48u, e);
            d = rdf32(sp + 12u) - rdf32(sp + 52u);
            wrf32(sp + 52u, d);
            sum = e * e + d * d;
            wrf32(sp + 4u, sum);
            if (!(rdf32(sp + 28u) > sum)) {
                break;
            }
            args = make_args(rd32(r12 + 132u), r12 + 304u, cur + 36u);
            ret = tc_call(0x8c047042u, &args);
            if (ret != node && ret != 0u) {
                break;
            }
            wrf32(sp + 28u, rdf32(sp + 4u));
            wr32(sp + 24u, node);
            break;
        }
        node = rd32(link + 308u);
    }
    return rd32(sp + 24u);
}
