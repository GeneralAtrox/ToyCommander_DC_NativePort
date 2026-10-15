#include "tc_rt.h"

void fn_8c0192e0(f32 param_fr4)
{
    /* r15 once the body below has allocated its 0x64-byte frame: 0x8cffe000 - 0x7c */
    const u32 sp = 0x8cffdf84u;
    TcArgs a = { 0 };
    u32 r0;
    u32 r3;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 fpul;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    /* 8c0192e0: r14 is never written here, so its entry value is kept for the callees that compare it. */
    sh4_set_r(14, sh4_r(14));

    /* 8c0192e0..8c0192f4: sts.l PR,@-r15 is not modelled (its slot is overwritten below). */
    tc_call(0x8c044ab0u, &a);
    tc_call(0x8c03832au, &a);
    tc_call(0x8c038542u, &a);
    tc_call(0x8c025cdeu, &a);

    /* 8c0192fa..8c019316 */
    if ((rd32(0x8c0a4110u) & 0x10u) != 0u) {
        a.r[0] = rd32(0x8c0a4124u);
        a.fr[0] = param_fr4;
        tc_call(0x8c064e48u, &a);
    } else {
        a.r[0] = rd32(0x8c0a76c4u);
        a.fr[0] = param_fr4;
        tc_call(0x8c064e48u, &a);
    }
    wr32(0x8c0fc3a8u, 0u);
    wrf32(0x8c0fc3acu, 0.0f);

    /* jmp 8c0189d0: the body below. Saves r13..r9 (PR is not readable here, so its slot is not written). */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));

    /* 8c0189de..8c0189ea */
    if (rd32(rd32(0x8c0c78a0u) + 0x128u) == 0u) {
        return;
    }

    /* 8c0189ee..8c0189fc */
    a.r[0] = 0x8c0fc4dcu;
    tc_call(0x8c0553fcu, &a);
    r11 = rd32(0x8c0c78a0u);
    r11 = rd32(r11 + 0x11cu);

    /* 8c018b7a..8c018b80: loop over the list, next pointer at +0x5c */
    while (r11 != 0u) {
        /* 8c018a34..8c018a3c */
        r3 = rd32(r11);
        r10 = 6u;
        if ((r3 & r10) != 0u) {
            /* 8c018a40..8c018a52 */
            r3 = rd32(r11) & 0xfffffffdu;
            wr32(r11, r3 | 4u);
            a.r[1] = rd32(r11 + 0x10u);
            a.r[0] = rd32(r11 + 0xcu);
            r9 = tc_call(0x8c0393f2u, &a);

            if (r9 != 0u) {
                /* 8c018a60..8c018a6c */
                a.r[0] = r11 + 0x50u;
                a.r[1] = r11 + 0x44u;
                fr0 = tc_callf(0x8c061378u, &a);
                fr0 = sh4_fsqrt_rm(fr0);

                /* 8c018a70..8c018a78 */
                fr4 = fr0;
                wrf32(sp, fr4);
                fr3 = rdf32(sp);
                fr4 = rdf32(0x8c018b9cu);

                if (fr3 > fr4) {
                    /* 8c018a7c..8c018af0 */
                    fr4 = rdf32(0x8c018ba0u);
                    fr3 = fr3 * fr4;
                    wrf32(sp + 0x8u, fr3);
                    fr2 = rdf32(sp);
                    fr2 = fr2 - fr3;
                    wrf32(sp, fr2);
                    fpul = tc_call(0x8c068220u, &a);
                    fr2 = rdf32(0x8c018bacu);
                    fr5 = rdf32(sp);
                    fr3 = (f32)(s32)fpul;
                    fr6 = rdf32(0x8c018bb0u);
                    fr7 = fr3;
                    fr7 = fr7 * fr2;
                    fr4 = 0.0f;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    fr0 = tc_callf(0x8c04f16cu, &a);
                    wrf32(sp + 0x4u, fr0);

                    fr6 = rdf32(r11 + 0x34u);
                    fr5 = rdf32(r11 + 0x28u);
                    fr4 = rdf32(r11 + 0x1cu);
                    wrf32(sp + 0x14u, fr6);
                    wrf32(sp + 0x10u, fr5);
                    wrf32(sp + 0xcu, fr4);
                    fr9 = rdf32(sp + 0xcu);
                    fr6 = rdf32(r11 + 0x44u);
                    fr8 = rdf32(sp + 0x10u);
                    fr7 = rdf32(r11 + 0x48u);
                    fr0 = rdf32(sp + 0x4u);
                    fr5 = rdf32(r11 + 0x4cu);
                    fr4 = rdf32(sp + 0x14u);
                    fr7 = fr7 + fr0 * fr8;
                    fr6 = fr6 + fr0 * fr9;
                    fr5 = fr5 + fr0 * fr4;
                    wrf32(r11 + 0x4cu, fr5);
                    wrf32(r11 + 0x48u, fr7);
                    wrf32(r11 + 0x44u, fr6);
                    fr3 = rdf32(sp + 0x8u);
                    wrf32(sp, fr3);
                }

                /* 8c018af2..8c018afc */
                a.r[0] = 2u;
                a.r[1] = 0x8c0c6cb4u;
                tc_call(0x8c050fe8u, &a);
                a.r[0] = r9;
                r0 = tc_call(0x8c040f38u, &a);

                /* 8c018b00..8c018b56: stores of the call result and the frame copies */
                wr32(sp + 0x4cu, r0);
                wr32(sp + 0x54u, 0u);
                wr32(sp + 0x50u, 0u);
                wr32(sp + 0x48u, r10);
                wr32(sp + 0x3cu, rd32(r11 + 0x44u));
                wr32(sp + 0x40u, rd32(r11 + 0x48u));
                wr32(sp + 0x44u, rd32(r11 + 0x4cu));
                wr32(sp + 0x18u, rd32(r11 + 0x14u));
                wr32(sp + 0x1cu, rd32(r11 + 0x18u));
                wr32(sp + 0x20u, rd32(r11 + 0x1cu));
                wr32(sp + 0x24u, rd32(r11 + 0x20u));
                wr32(sp + 0x28u, rd32(r11 + 0x24u));
                wr32(sp + 0x2cu, rd32(r11 + 0x28u));
                wr32(sp + 0x30u, rd32(r11 + 0x2cu));
                wr32(sp + 0x34u, rd32(r11 + 0x30u));
                wr32(sp + 0x38u, rd32(r11 + 0x34u));

                /* 8c018b56..8c018b74 */
                fr3 = rdf32(sp);
                wrf32(0x8c0c6cecu, fr3);
                tc_call(0x8c05b410u, &a);

                a.r[0] = sp + 0x18u;
                a.r[1] = 0x8c0c6cb4u;
                a.r[2] = 5u;
                tc_call(0x8c05ba5au, &a);
                tc_call(0x8c05b41au, &a);

                a.r[0] = sp + 0x18u;
                a.r[1] = 2u;
                sh4_set_r(14, sh4_r(14));
                tc_call(0x8c05d42cu, &a);
            }
        }

        /* 8c018b78..8c018b7a */
        r11 = rd32(r11 + 0x5cu);
    }
}
