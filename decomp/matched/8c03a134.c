#include "tc_rt.h"

void fn_8c03a134(s32 param_2)
{
    u32 p = (u32)param_2;
    u32 r10 = rd32(p + 268u);
    u32 r11 = rd32(r10 + 524u);
    u32 a;
    u32 r9;
    u32 r12;
    u32 r13;
    u32 local_c;
    u32 mask;
    u32 k;
    u32 cnt;
    u32 idx;
    u32 x;
    u32 ret;
    u32 r5;
    u32 r6;
    u32 g;
    u32 g2;
    u32 t2;
    u32 t3;
    f32 lf;
    f32 fr0;
    f32 t;
    f32 f4;
    f32 c284;
    f32 c288;
    f32 q;
    f32 q2;
    f32 u;
    f32 fr3;
    f32 fr4;

    if (r11 == 0u || rd32(r11 + 8u) == 0u) {
        return;
    }

    a = rd32(r10 + 528u);
    r12 = rd32(p + 264u);

    {
        TcArgs c1 = {{r12 + 168u}, {0}, {a}};
        c1.fr[0] = rdf32(r12 + 8u);
        c1.fr[1] = rdf32(r12 + 0x14u);
        c1.fr[2] = rdf32(r12 + 0x20u);
        fr0 = tc_callf(0x8c061394u, &c1);
    }

    t = fr0 * rdf32(0x8c03a274u);
    r9 = 0x4000u;
    lf = t;
    if (0.0f > t) {
        r9 = 0xffffc000u;
        lf = -t;
    }

    r13 = rd32(a + 4u);
    r12 = rd32(r11 + 12u);

    {
        TcArgs c2 = {{p}, {0}, {0}};
        local_c = tc_call(0x8c0104feu, &c2);
    }

    mask = 1u;
    k = rd32(r10 + 532u);
    cnt = rd32(r11 + 8u);
    if ((s32)cnt <= 0) {
        return;
    }

    do {
        idx = rd32(r12);
        if (idx != 0xffffffffu) {
            f4 = rdf32(r12 + 4u);
            if (f4 > 0.0f) {
                x = local_c + idx * 24u + 0x24u;
                {
                    TcArgs c3 = {{r13}, {0}, {x}};
                    ret = tc_call(0x8c014aecu, &c3);
                }
                wr16(x, (u16)ret);

                if ((k & mask) == 0u) {
                    t2 = rd32(r13 + 0x14u);
                    if (t2 == 0u) {
                        g = rd32(0x8c0a76c4u);
                        c284 = rdf32(0x8c03a284u);
                        q = f4 * c284;
                        q2 = lf / q;
                        c288 = rdf32(0x8c03a288u);
                        wr32(r13 + 0x14u, g);
                        u = q2 * c288;
                        wr32(r13 + 0x18u, (u32)sh4_ftrc(u));
                    }

                    t2 = rd32(r13 + 0x14u);
                    g2 = rd32(0x8c0a76c4u);
                    if (g2 > t2 + 5000u) {
                        r6 = rd32(r13 + 0xcu);
                        r5 = 0u;
                    } else {
                        t3 = rd32(r13 + 0x14u);
                        {
                            TcArgs c5 = {{g2 - t3}, {0}, {0}};
                            c5.rlo[0] = 5000u; /* Shc_DivU32: r0 = divisor (r11 = 5000), r1 = dividend */
                            c5.rlo[1] = g2 - t3;
                            ret = tc_call(0x8c067d18u, &c5);
                        }
                        fr3 = (f32)(s32)ret;
                        if ((s32)ret < 0) {
                            fr3 = fr3 + 4294967296.0f;
                        }
                        g = rd32(r13 + 0x18u);
                        fr3 = -fr3;
                        fr4 = fr3 + 1.0f;
                        fr3 = (f32)(s32)g;
                        r6 = rd32(r13 + 0xcu) + r9;
                        fr3 = fr3 * fr4;
                        r5 = (u32)sh4_ftrc(fr3);
                    }
                } else {
                    wr32(r13 + 0x14u, 0u);
                    c284 = rdf32(0x8c03a284u);
                    q = f4 * c284;
                    r6 = rd32(r13 + 0xcu) + r9;
                    q2 = lf / q;
                    c288 = rdf32(0x8c03a288u);
                    u = q2 * c288;
                    r5 = (u32)sh4_ftrc(u);
                }

                {
                    TcArgs c4 = {{r13, r5, r6}, {0}, {0}};
                    tc_call(0x8c014a74u, &c4);
                }
            }
        }

        mask <<= 1;
        r12 += 12u;
        cnt -= 1u;
        r13 += 0x1cu;
    } while ((s32)cnt > 0);
}
