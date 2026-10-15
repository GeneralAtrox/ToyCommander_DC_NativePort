#include "tc_rt.h"

static TcArgs zero_args(void)
{
    TcArgs a = {
        {0u, 0u, 0u, 0u},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
        {0u, 0u, 0u, 0u}
    };
    return a;
}

void fn_8c078d5c(s32 param_1, u32 param_2)
{
    const u32 L = 0x8cffdfbcu; /* r15 after the prologue: 0x8cffe000 - 0x44 */
    f32 C1;
    f32 C2;
    const f32 one = 1.0f;
    const u32 P = (u32)param_1;
    u32 R;
    u32 r8;
    u32 r11;
    u32 p8;
    u32 v;
    s32 t4;
    s32 iv;
    s32 iH;
    s32 iJ;
    f32 f5;
    f32 f4;
    f32 f3;
    f32 g;
    f32 two;
    f32 fa;
    f32 fb;
    f32 fx;
    f32 fy;
    f32 fz;
    f32 ta;
    f32 tb;
    f32 w4;
    f32 K;
    f32 G1;
    f32 G2;
    f32 G4;
    f32 G5;
    f32 X;
    TcArgs a;

    wr32(L, P);
    R = rd32(P + 0x20u);
    if (R == 0u) {
        return;
    }

    f5 = rdf32(param_2);
    f4 = rdf32(param_2 + 4u);
    f3 = rdf32(param_2 + 8u);
    wrf32(L + 0x24u, f3);
    g = rdf32(param_2 + 12u);
    wrf32(L + 0x20u, g);

    two = one + one;
    fa = f5 + two;
    fb = f4 + two;
    t4 = sh4_ftrc(fa);
    wr32(L + 4u, (u32)t4);
    r8 = (u32)sh4_ftrc(fb);
    wr32(L + 0x1cu, r8);

    r11 = rd32(R + 0x18u);
    p8 = rd32(R + 4u) + (r11 << 2);
    wr32(L + 8u, p8);
    if ((s32)r11 >= (s32)rd32(R + 0xcu)) {
        return;
    }

    for (;;) {
        if (r11 == rd32(R + 0x10u)) {
            if ((rd32(P + 0x14u) & 0x10000u) != 0u) {
                /* dd4 block */
                t4 = (s32)rd32(L + 4u);
                ta = (f32)t4;
                tb = (f32)(s32)r8;
                C1 = rdf32(0x8c078eb0u);
                fz = ta + C1;
                fx = tb + C1;
                wrf32(L + 0x18u, fz);
                wrf32(L + 0xcu, fx);
                K = rdf32(R + 0x28u);
                fy = ta + K;
                fy = fy + one;
                wrf32(L + 0x10u, fy);
                G1 = rdf32(0x8c0fcdfcu);
                w4 = tb + G1;
                w4 = w4 + two;
                wrf32(L + 0x14u, w4);
                G2 = rdf32(0x8c110dfcu);
                X = rdf32(L + 0x18u);
                if (G2 > X) {
                    wrf32(L + 0x18u, G2);
                }
                X = rdf32(L + 0x10u);
                G2 = rdf32(0x8c110e04u);
                if (X > G2) {
                    wrf32(L + 0x10u, G2);
                }
                X = rdf32(L + 0xcu);
                G4 = rdf32(0x8c110e00u);
                if (G4 > X) {
                    wrf32(L + 0xcu, G4);
                }
                X = rdf32(L + 0x14u);
                G5 = rdf32(0x8c110e08u);
                if (X > G5) {
                    wrf32(L + 0x14u, G5);
                }

                a = zero_args();
                a.r[0] = 0x8c0fc51cu;
                (void)tc_call(0x8c0553fcu, &a);

                a = zero_args();
                a.fr[0] = rdf32(L + 0x18u);
                a.fr[1] = rdf32(L + 0xcu);
                a.fr[2] = rdf32(L + 0x10u);
                a.fr[3] = rdf32(L + 0x14u);
                a.r[0] = 0u;
                a.r[1] = rd32(R + 0x2cu);
                (void)tc_call(0x8c08f1f2u, &a);
            }
            /* LAB_8c078e70 */
            wr32(0x8c0a7844u, rd32(R + 0x30u));
        } else {
            if (rd32(R + 0x14u) == r11 && (rd32(P + 0x14u) & 0x8000u) != 0u) {
                wr32(0x8c0a7844u, 0xff000000u);
            } else if (rd32(R + 8u) != 0u) {
                wr32(0x8c0a7844u, rd32(rd32(R + 8u) + (r11 << 2)));
            } else {
                wr32(0x8c0a7844u, rd32(P + 0x3cu));
            }
        }
        /* LAB_8c078e8a / ef2 */
        wr32(0x8c0a7848u, 0xffffffffu);

        /* LAB_8c078ef4 */
        v = rd32(p8);
        wr32(L - 4u, v);
        fz = (f32)(s32)r8;
        t4 = (s32)rd32(L + 4u);
        fx = (f32)t4;
        a = zero_args();
        a.fr[0] = fx;
        a.fr[1] = fz;
        a.s[0] = v;
        (void)tc_call(0x8c0531c4u, &a);

        two = one + one;
        G1 = rdf32(0x8c0fcdfcu);
        fx = G1 + two;
        iv = sh4_ftrc(fx);
        C2 = rdf32(0x8c078f90u);
        fy = rdf32(L + 0x20u);
        fy = fy - G1;
        fy = fy + C2;
        r8 = r8 + (u32)iv;
        iH = sh4_ftrc(fy);
        if ((s32)r8 > iH) {
            /* LAB_8c078f34 */
            if ((rd32(P + 0x14u) & 0x4000u) == 0u) {
                return;
            }
            K = rdf32(R + 0x28u);
            iv = sh4_ftrc(K);
            wr32(L + 4u, rd32(L + 4u) + (u32)iv + 2u);
            fx = rdf32(L + 0x24u);
            t4 = (s32)rd32(L + 4u);
            fx = fx - K;
            r8 = rd32(L + 0x1cu);
            fx = fx + C2;
            iJ = sh4_ftrc(fx);
            if (t4 > iJ) {
                return;
            }
        }
        /* LAB_8c078f62 */
        p8 = p8 + 4u;
        wr32(L + 8u, p8);
        r11 = r11 + 1u;
        if ((s32)r11 >= (s32)rd32(R + 0xcu)) {
            return;
        }
    }
}
