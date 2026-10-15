#include "tc_rt.h"

void fn_8c0188da(void)
{
    TcArgs a = {{0u}, {0.0f}, {0u}};
    u32 sp;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r7;
    u32 r9;
    u32 r10;
    u32 r12;
    u32 r13;
    f32 fr4;

    /* Prologue: r13..r8 and PR are saved below 0x8cffe000, then r15 -= 4 (frame of 32 bytes). */
    sp = 0x8cffe000u - 32u;

    r3 = 0x8c0c78a0u;
    r4 = rd32(r3);
    r2 = rd32(r4 + 0x128u);
    if (r2 == 0u) {
        return;
    }
    r13 = rd32(r4 + 0x11cu);

    while (r13 != 0u) {
        r10 = 0u;
        r2 = rd32(r13);
        if ((r2 & 1u) == 0u) {
            if ((rd32(r13) & 4u) == 0u) {
                r13 = rd32(r13 + 0x5cu);
            }
            else {
                wr32(r13, r10);
                a.r[0] = r13;
                r13 = tc_call(0x8c0187f4u, &a);
            }
        }
        else {
            r2 = rd32(r13);
            r3 = (r2 & 0xfffffffeu) | 2u;
            wr32(r13, r3);
            r12 = rd32(r13 + 4u);
            r12 = rd32(r12 + 0x108u);
            a.r[0] = r13 + 0x14u;
            a.r[1] = r12;
            a.r[2] = rd32(r13 + 8u);
            tc_call(0x8c0113b8u, &a);

            a.r[0] = rd32(r13 + 0xcu);
            a.r[1] = rd32(r13 + 0x10u);
            r9 = tc_call(0x8c03941cu, &a);
            if (r9 != 0u) {
                sp -= 4u;
                wr32(sp, 0x8c011502u);
                sp -= 4u;
                wr32(sp, r10);
                r3 = rd32(r13 + 8u);
                sp -= 4u;
                wr32(sp, r3);
                sp -= 4u;
                wr32(sp, r12);

                a.r[0] = r9;
                r4 = tc_call(0x8c040f5au, &a);

                r7 = rd32(sp);
                sp += 4u;
                a.r[0] = r4;
                a.r[1] = 0u;
                a.r[2] = r12;
                a.r[3] = r7;
                a.s[0] = rd32(sp);
                a.s[1] = rd32(sp + 4u);
                a.s[2] = rd32(sp + 8u);
                tc_call(0x8c065df6u, &a);
                sp += 12u;
            }

            a.r[0] = rd32(r13 + 0xcu);
            a.r[1] = rd32(r13 + 0x10u);
            r10 = tc_call(0x8c039550u, &a);
            if (r10 != 0u) {
                r2 = rd32(0x8c0a7304u);
                r12 += 0x24u;
                if (r2 == 0u) {
                    fr4 = 0.0f;
                    wrf32(sp, fr4);
                    a.r[0] = r10;
                    r4 = tc_call(0x8c040ff2u, &a);

                    sp -= 4u;
                    wr32(sp, 1u);
                    a.fr[0] = rdf32(sp + 4u);
                    a.r[0] = r4;
                    a.r[1] = r12;
                    a.r[2] = 0u;
                    a.r[3] = 0u;
                    a.s[0] = rd32(sp);
                    tc_call(0x8c04ba3au, &a);
                    sp += 4u;
                }
            }

            a.r[0] = r13;
            tc_call(0x8c018234u, &a);
            r13 = rd32(r13 + 0x5cu);
        }
    }
}
