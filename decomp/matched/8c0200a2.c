#include "tc_rt.h"

u32 fn_8c0200a2(s32 param_r4, s32 param_r5)
{
    TcArgs ca1 = {{0}};
    TcArgs ca2 = {{0}};
    u32 sp = 0x8cffdfd0u; /* r15 after the prologue: 0x8cffe000 - 0x30 */
    u32 r4 = (u32)param_r4;
    u32 r5 = (u32)param_r5;
    u32 g, a, b, c, d, h, node, e, flags, gg, p, r8, ret;
    f32 best, v;

    wr32(sp, r5); /* mov.l r5,@r15 (delay slot, always executed) */
    if (r4 == 0) {
        return 0;
    }
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    g = rd32(0x8c0c78a0u);
    r4 = (r4 - 1u) << 2;
    a = rd32(g + 456u);
    b = rd32(a + r4);
    c = rd32(b + 256u);
    if ((s32)rd32(c) < 2) {
        return 0;
    }

    d = rd32(b + 264u);
    r8 = d + 0x24u;
    wrf32(sp + 4u, rdf32(0x8c0201d8u));
    h = rd32(g + 552u);
    ret = 0;
    node = h;
    while (node != 0) {
        e = rd32(node + 268u);
        flags = rd32(node + 100u);
        if ((flags & 2u) == 0) {
            gg = rd32(e + 292u);
            if (gg != 0xfffffffeu && gg == rd32(sp)) {
                p = rd32(node + 264u);
                ca1.r[0] = sp + 8u;
                ca1.r[1] = r8;
                ca1.r[2] = p + 0x24u;
                tc_call(0x8c01ea0cu, &ca1);
                ca2.r[0] = sp + 8u;
                v = tc_callf(0x8c0612e4u, &ca2);
                best = rdf32(sp + 4u);
                if (best > v) {
                    wrf32(sp + 4u, v);
                    ret = rd32(node + 132u);
                }
            }
        }
        node = rd32(e + 308u);
    }
    return ret;
}
