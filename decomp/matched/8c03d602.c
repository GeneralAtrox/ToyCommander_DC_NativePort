#include "tc_rt.h"

/* Builds the arguments for a call. sp is r15 at the call: s[i] = @(4*i,r15).
 * The original never sets fr4..fr11 for these calls, so they are passed as 0. */
static TcArgs make_args(u32 r4, u32 r5, u32 r6, u32 r7, u32 sp)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(sp + 4 * i);
    }
    return a;
}

void fn_8c03d602(s32 param_1)
{
    TcArgs args;
    const u32 sp_call = 0x8cffdfe8u; /* r15 after the prologue pushes */
    const u32 sp_tail = 0x8cffe000u; /* r15 after the epilogue pops */
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;

    r12 = (u32)param_1;
    r7 = 0xfffffffeu;
    r6 = 4u;
    r10 = 1u;
    r9 = 0xbu;
    r11 = 0u;
    r13 = 0x8c0d5904u;

    while ((s32)r6 > 0) {
        r2 = rd32(r13);
        if ((r2 & r9) != 0u) {
            r1 = rd32(r13 + 156u);
            if (r1 != 0u) {
                r2 = rd32(r13 + 156u);
                if ((s32)r2 > 0) {
                    r4 = r11;
                    r5 = r13 + 160u;
                    do {
                        r1 = rd32(r5);
                        if (r1 == r12) {
                            r4 = rd32(r13 + 132u);
                            if (r4 != 0u) {
                                r5 = rd32(r4 + 268u);
                                wr32(r5 + 320u, r11);
                                r3 = rd32(r4 + 100u) & r7;
                                wr32(r4 + 100u, r3);
                            }
                            r2 = rd32(r12 + 100u);
                            wr32(r12 + 100u, r2 | r10);

                            args = make_args(r13, r5, r6, r7, sp_call);
                            (void)tc_call(0x8c03d100u, &args);

                            r5 = r12;
                            args = make_args(r13, r5, r6, r7, sp_call);
                            (void)tc_call(0x8c03d474u, &args);

                            wr32(r13 + 132u, r12);
                            wr32(r13 + 140u, r11);
                            r4 = rd32(r12 + 268u);
                            wr32(r4 + 320u, r13);

                            args = make_args(r13, r5, r6, r7, sp_tail);
                            (void)tc_call(0x8c03d3ecu, &args);
                            return;
                        }
                        r2 = rd32(r13 + 156u);
                        r4 = r4 + 1u;
                        r5 = r5 + 4u;
                    } while ((s32)r4 < (s32)r2);
                }
            }
        }
        r6 = r6 - 1u;
        r13 = r13 + 620u;
    }
}
