#include "tc_rt.h"

void fn_8c043cb4(s32 param_1)
{
    /* r15 after the prologue: 0x8cffe000 - 0x1c (7 pushes) - 0x34 */
    u32 f = 0x8cffdfb0u;
    u32 p = (u32)param_1;
    u32 a;
    u32 g;
    u32 rr;
    u32 t;
    u32 q1;
    u32 q2;
    u32 q3;
    u32 x40;
    u32 x3c;
    u32 s;
    u32 k;
    u32 i;
    u32 idx;
    u32 e;
    u32 base;
    u32 r9v;
    u32 r13v;
    u32 r0v;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    TcArgs args;
    int j;

    wr32(f + 0x00u, p);
    a = rd32(p + 4u);
    wr32(f + 0x10u, rd32(a + 0x108u));
    g = rd32(rd32(0x8c0c78a0u) + 0xccu);
    wr32(f + 0x14u, g + 0xacu);

    fr2 = rdf32(g + 0xcu);
    fr0 = rdf32(g + 0x24u);
    fr3 = (f32)(s32)rd32(p + 8u);
    fr2 = fr0 * fr3 + fr2;
    wrf32(f + 0x18u, fr2);

    fr2 = rdf32(g + 0x10u);
    fr0 = rdf32(g + 0x28u);
    fr3 = (f32)(s32)rd32(p + 0xcu);
    fr2 = fr0 * fr3 + fr2;
    wrf32(f + 0x24u, fr2);

    fr2 = rdf32(g + 0x14u);
    fr0 = rdf32(g + 0x2cu);
    fr3 = (f32)(s32)rd32(p + 0x10u);
    fr2 = fr0 * fr3 + fr2;
    wrf32(f + 0x30u, fr2);

    x40 = rd32(g + 0x40u);
    x3c = rd32(g + 0x3cu);
    q1 = x40 * x3c;
    wr32(f + 0x1cu, q1);
    rr = rd32(p + 0x10u);
    q2 = q1 * rr;
    wr32(f + 0x08u, q2);
    s = rd32(p + 0xcu);
    q3 = x3c * s;
    wr32(f + 0x20u, q3);
    wr32(f + 0x0cu, rr);
    t = rd32(p + 0x1cu);
    if ((s32)rr >= (s32)t) {
        return;
    }

    for (;;) {
        /* LAB_8c043d42 */
        wrf32(f + 0x2cu, rdf32(f + 0x24u));
        wr32(f + 0x04u, rd32(f + 0x20u));
        k = rd32(p + 0xcu);
        while ((s32)k < (s32)rd32(p + 0x18u)) {
            /* LAB_8c043d56 */
            wrf32(f + 0x28u, rdf32(f + 0x18u));
            i = rd32(p + 8u);
            while ((s32)i < (s32)rd32(p + 0x14u)) {
                /* LAB_8c043d66 */
                idx = rd32(f + 0x08u) + i + rd32(f + 0x04u);
                base = rd32(f + 0x14u);
                e = base + idx * 12u;
                r9v = e;
                r13v = rd32(e);
                if (r13v != 0u) {
                    for (;;) {
                        /* LAB_8c043d84 */
                        if (rd32(r13v + 4u) == rd32(p + 4u)) {
                            /* LAB_8c043d8e: call 8c05fc28 */
                            args.r[0] = g + 0x5cu;
                            args.r[1] = f + 0x28u;
                            args.r[2] = rd32(f + 0x10u);
                            args.r[3] = 0u;
                            for (j = 0; j < 8; j++) {
                                args.fr[j] = 0.0f;
                                args.s[j] = 0u;
                            }
                            for (j = 0; j < 4; j++) {
                                args.rlo[j] = 0u;
                            }
                            r0v = tc_call(0x8c05fc28u, &args);
                            if (r0v == 0u) {
                                /* LAB_8c043da0 */
                                wr32(r13v + 8u, 0u);
                                wr32(r9v, rd32(r13v));
                                wr32(g + 0x58u, rd32(g + 0x58u) - 1u);
                            }
                            break;
                        }
                        /* LAB_8c043dc0 */
                        r9v = r13v;
                        r13v = rd32(r13v);
                        if (r13v == 0u) {
                            break;
                        }
                    }
                }
                /* LAB_8c043dc8 */
                wrf32(f + 0x28u, rdf32(f + 0x28u) + rdf32(g + 0x24u));
                i = i + 1u;
            }
            /* LAB_8c043dde */
            wrf32(f + 0x2cu, rdf32(f + 0x2cu) + rdf32(g + 0x28u));
            k = k + 1u;
            wr32(f + 0x04u, rd32(f + 0x04u) + rd32(g + 0x3cu));
        }
        /* LAB_8c043dfc */
        wr32(f + 0x0cu, rd32(f + 0x0cu) + 1u);
        wrf32(f + 0x30u, rdf32(f + 0x30u) + rdf32(g + 0x2cu));
        wr32(f + 0x08u, rd32(f + 0x08u) + rd32(f + 0x1cu));
        if ((s32)rd32(f + 0x0cu) >= (s32)rd32(p + 0x1cu)) {
            break;
        }
    }
}
