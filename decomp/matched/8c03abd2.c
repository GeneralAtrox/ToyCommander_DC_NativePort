#include "tc_rt.h"

void fn_8c03abd2(s32 param_2)
{
    /* r15 is 0x8cffe000 at entry; the prologue pushes 0x18 bytes and then
       reserves 0x54 bytes of locals, so sp is the frame base at r15 */
    u32 sp = 0x8cffe000u - 0x18u - 0x54u;
    u32 obj = (u32)param_2;
    u32 self;
    u32 n;
    u32 p;
    u32 sub;
    u32 res;
    u32 g;
    u32 node;
    u32 r9;
    u32 m;
    u32 v24;
    u32 v28;
    f32 fr3;
    f32 fr4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    f32 ret;

    self = rd32(obj + 0x84u);
    n = rd32(rd32(self + 0x10cu) + 0x20cu);
    if (n == 0u) {
        return;
    }
    if ((rd32(n + 0x48u) & 0x1000u) == 0u) {
        return;
    }
    p = rd32(n + 0x7cu);
    if ((s32)rd32(p) <= 0) {
        return;
    }

    sub = rd32(self + 0x108u);
    {
        TcArgs a1 = {0};
        a1.r[0] = sp + 0x30u;
        a1.r[1] = sub;
        tc_call(0x8c062e1eu, &a1);
    }

    v24 = rd32(sub + 0x24u);
    v28 = rd32(sub + 0x28u);
    wr32(sp + 0x24u, v24);
    wr32(sp + 0x28u, v28);
    wr32(sp + 0x2cu, rd32(sub + 0x2cu));
    wrf32(sp + 0x4u, rdf32(obj + 0x7cu));
    wrf32(sp + 0x0u, rdf32(obj + 0x78u));

    {
        TcArgs a2 = {0};
        a2.r[0] = rd32(p);
        res = tc_call(0x8c040e98u, &a2);
    }

    if (res != 0u) {
        TcArgs a3 = {0};
        a3.r[0] = res;
        a3.fr[0] = rdf32(sp + 0x4u);
        a3.fr[1] = rdf32(sp + 0x0u);
        tc_call(0x8c01592au, &a3);
    }

    fr4 = rdf32(p + 0x4u);
    fr3 = fr4;
    fr3 = fr3 * fr4;
    wrf32(sp + 0x8u, fr3);

    g = rd32(0x8c0c78a0u);
    node = rd32(g + 0x228u);
    while (node != 0u) {
        r9 = rd32(node + 0x10cu);
        if (node != self && (rd32(node + 0x64u) & 0x2u) == 0u
            && (s32)rd32(r9 + 0x128u) > 0) {
            m = rd32(node + 0x108u);

            f9 = rdf32(sp + 0x24u);
            f7 = rdf32(m + 0x24u);
            f8 = rdf32(sp + 0x28u);
            f6 = rdf32(m + 0x28u);
            f9 = f9 - f7;
            f5 = rdf32(sp + 0x2cu);
            fr4 = rdf32(m + 0x2cu);
            f8 = f8 - f6;
            f5 = f5 - fr4;
            wrf32(sp + 0x14u, f5);
            wrf32(sp + 0x10u, f8);
            wrf32(sp + 0x0cu, f9);

            {
                TcArgs a4 = {0};
                a4.r[0] = sp + 0x18u;
                a4.r[1] = sp + 0x30u;
                a4.r[2] = sp + 0x0cu;
                tc_call(0x8c062d38u, &a4);
            }

            {
                TcArgs a5 = {0};
                a5.r[0] = sp + 0x18u;
                ret = tc_callf(0x8c0612e4u, &a5);
            }

            fr3 = rdf32(sp + 0x8u);
            if (fr3 > ret) {
                TcArgs a6 = {0};
                a6.r[0] = sp + 0x18u;
                a6.r[1] = res;
                a6.r[2] = rd32(r9 + 0x128u);
                a6.fr[1] = rdf32(sp + 0x0u);
                a6.fr[2] = rdf32(p + 0x4u);
                a6.fr[0] = rdf32(sp + 0x4u);
                tc_call(0x8c015f9cu, &a6);
            }
        }
        node = rd32(r9 + 0x134u);
    }
}
