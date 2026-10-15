#include "tc_rt.h"

void fn_8c0370e6(f32 param_fr8)
{
    TcArgs args = {0};
    u32 p;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r11;
    u32 r12;
    u32 r13;

    /* prologue: mov.l r13,@-r15 ... r10,@-r15, then the local slot at 0x8cffdfe8 */
    wr32(0x8cffdffc, sh4_r(13));
    wr32(0x8cffdff8, sh4_r(12));
    wr32(0x8cffdff4, sh4_r(11));
    wr32(0x8cffdff0, sh4_r(10));

    p = rd32(0x8c0c78a0);
    if (rd32(p + 0x23c) != 0) {
        r4 = rd32(p + 0x234);
        r11 = 2;
        r12 = 4;

        /* loop 1: walk the list from 0x234, calling 8c03591e / 8c035a0c */
        while (r4 != 0) {
            r13 = rd32(r4 + 0x10c);
            r3 = rd32(r4 + 0x64);
            if ((r3 & r11) == 0 && (r3 & r12) != 0) {
                r5 = rd32(r4 + 0x108);
                r3 = rd32(r5 + 0x114);
                if ((r3 & r12) != 0) {
                    r3 &= 0xfffffffeu;
                    wr32(r5 + 0x114, r3);
                    if (rd32(rd32(r4 + 0x100)) == 10) {
                        sh4_set_r(14, sh4_r(14));
                        args.r[0] = r4;
                        tc_call(0x8c03591e, &args);
                    } else {
                        r5 = rd32(r4 + 0x100);
                        wr32(0x8cffdfe8, r5);
                        r5 = rd32(r5);
                        if (r5 == 11 || r5 == 12) {
                            args.r[0] = r4;
                            tc_call(0x8c035a0c, &args);
                        }
                    }
                }
            }
            r4 = rd32(r13 + 0x2bc);
        }

        /* loop 2: walk the list from *0x8c0c78a0 + 0x234, calling 8c036a18 / 8c036b44 / 8c036cf0 */
        r13 = rd32(rd32(0x8c0c78a0) + 0x234);
        while (r13 != 0) {
            r3 = rd32(r13 + 0x64);
            if ((r3 & r11) == 0) {
                r4 = rd32(r13 + 0x108);
                r3 = rd32(r4 + 0x114);
                if ((r3 & r12) != 0) {
                    if (rd32(rd32(r13 + 0x100)) == 10) {
                        sh4_set_r(14, sh4_r(14));
                        args.r[0] = r13;
                        args.r[1] = 1;
                        args.fr[4] = param_fr8;
                        tc_call(0x8c036a18, &args);
                    } else if (rd32(rd32(r13 + 0x100)) == 11) {
                        sh4_set_r(14, sh4_r(14));
                        args.r[0] = r13;
                        args.r[1] = 1;
                        args.fr[4] = param_fr8;
                        tc_call(0x8c036b44, &args);
                    } else if (rd32(rd32(r13 + 0x100)) == 12) {
                        sh4_set_r(14, sh4_r(14));
                        args.r[0] = r13;
                        args.r[1] = 1;
                        args.fr[4] = param_fr8;
                        tc_call(0x8c036cf0, &args);
                    }
                }
            }
            r4 = rd32(r13 + 0x10c);
            r13 = rd32(r4 + 0x2bc);
        }

        /* loop 3: walk the list again, calling 8c03579c and 8c04472a */
        r13 = rd32(rd32(0x8c0c78a0) + 0x234);
        while (r13 != 0) {
            r3 = rd32(r13 + 0x64);
            if ((r3 & r11) == 0) {
                r4 = rd32(r13 + 0x108);
                r3 = rd32(r4 + 0x114);
                if ((r3 & r12) != 0) {
                    args.r[0] = r13;
                    args.r[1] = 1;
                    tc_call(0x8c03579c, &args);
                    r3 = rd32(r13 + 0x64);
                    if ((r3 & 0x10) == 0) {
                        sh4_set_r(14, sh4_r(14));
                        args.r[0] = r13 + 0xa4;
                        tc_call(0x8c04472a, &args);
                    }
                }
            }
            r4 = rd32(r13 + 0x10c);
            r13 = rd32(r4 + 0x2bc);
        }
    }
}
