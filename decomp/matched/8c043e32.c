#include "tc_rt.h"

/* The callee's stack words: s[i] = @(4*i, r15) at the call. */
static void fill_stack_words(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c043e32(s32 param_2)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes 7 words (28 bytes),
       then r15 -= 164, so the frame starts at sp. */
    u32 sp = 0x8cffe000u - 28u - 164u;
    u32 r1 = 0u, r2 = 0u, r3 = 0u, r4 = 0u, r5 = 0u, r6 = 0u, r7 = 0u;
    u32 r8 = 0u, r9 = 0u, r10 = 0u, r11 = 0u, r12 = 0u, r13 = 0u;
    u32 mode = 0u, g = 0u, s0 = 0u, ret = 0u;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    f32 fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;

    /* prologue: save r13..r8 (PR is not reachable from C) */
    wr32(sp + 188u, sh4_r(13));
    wr32(sp + 184u, sh4_r(12));
    wr32(sp + 180u, sh4_r(11));
    wr32(sp + 176u, sh4_r(10));
    wr32(sp + 172u, sh4_r(9));
    wr32(sp + 168u, sh4_r(8));

    wr32(sp + 8u, (u32)param_2);
    r12 = sp + 0x54u;
    g = rd32((u32)param_2 + 4u);
    r13 = rd32(g + 0x10cu);
    mode = rd32(r13 + 0x54u);

    if (mode == 1u || mode == 2u) {
        /* LAB_8c043e62 */
        r13 = rd32(g + 0x108u);
        fr3 = rdf32(r13 + 0x4cu);
        fr2 = rdf32(r13 + 0x50u);
        fr4 = (fr2 > fr3) ? rdf32(r13 + 0x50u) : rdf32(r13 + 0x4cu);
        fr4 = sh4_fsqrt_rm(fr4);
        r5 = r13 + 0x24u;
        {
            TcArgs a = {0};

            a.r[0] = r12;
            a.r[1] = r5;
            a.fr[0] = fr4;
            fill_stack_words(&a, sp);
            tc_call(0x8c034396u, &a);
        }
        r2 = 0x8c05f198u;
    } else if (mode == 3u) {
        /* LAB_8c043ea4 */
        r11 = rd32(g + 0x108u);
        fr3 = rdf32(r11 + 0x4cu);
        fr2 = rdf32(r11 + 0x50u);
        fr4 = (fr2 > fr3) ? rdf32(r11 + 0x50u) : rdf32(r11 + 0x4cu);
        fr4 = sh4_fsqrt_rm(fr4);
        fr7 = rdf32(r11 + 0x20u);
        fr5 = rdf32(r11 + 0x14u);
        fr6 = rdf32(r11 + 0x08u);
        wrf32(sp + 0x30u, fr7);
        wrf32(sp + 0x2cu, fr5);
        wrf32(sp + 0x28u, fr6);
        fr6 = rdf32(sp + 0x28u);
        fr5 = rdf32(sp + 0x2cu);
        fr7 = fr4;
        fr5 = fr5 * fr7;
        fr4 = rdf32(sp + 0x30u);
        fr6 = fr6 * fr7;
        fr4 = fr4 * fr7;
        wrf32(sp + 0x30u, fr4);
        wrf32(sp + 0x2cu, fr5);
        wrf32(sp + 0x28u, fr6);
        r5 = r11 + 0x24u;
        fr8 = rdf32(r5);
        fr5 = rdf32(sp + 0x28u);
        fr9 = rdf32(r11 + 0x28u);
        fr6 = rdf32(sp + 0x2cu);
        fr5 = fr5 + fr8;
        fr4 = rdf32(r11 + 0x2cu);
        fr7 = rdf32(sp + 0x30u);
        fr6 = fr6 + fr9;
        fr7 = fr7 + fr4;
        wrf32(sp + 0x30u, fr7);
        wrf32(sp + 0x2cu, fr6);
        wrf32(sp + 0x28u, fr5);

        /* r13 still holds rd32(g + 0x10c) from the entry test */
        r4 = rd32(r13 + 0x74u);
        r3 = 0u;
        r4 = r4 + (((s32)r3 > (s32)r4) ? 1u : 0u);
        r4 = (u32)(((s32)r4) >> 1);
        {
            TcArgs a = {0};

            a.r[0] = r4;
            fill_stack_words(&a, sp);
            fr0 = tc_callf(0x8c0611d0u, &a);
        }
        fr5 = rdf32(r13 + 0x6cu);
        fr5 = fr5 * fr0;
        r5 = r11 + 0x24u;
        r6 = sp + 0x28u;
        fr4 = rdf32(0x8c04402cu);
        {
            TcArgs a = {0};

            a.r[0] = r12;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            fill_stack_words(&a, sp);
            tc_call(0x8c0343b4u, &a);
        }
        r2 = 0x8c05f1a6u;
    } else {
        return;
    }

    /* LAB_8c043f40 */
    wr32(sp + 0x0cu, r2);
    r3 = 0x8c0c78a0u;
    r1 = rd32(r3);
    r2 = rd32(r1 + 0xccu);
    r6 = r2;
    wr32(sp + 0x00u, r6);
    r2 = r6 + 0xacu;
    wr32(sp + 0x14u, r2);
    r2 = rd32(sp + 0x08u) + 8u;
    r7 = r2;
    wr32(sp + 0x04u, r7);
    r2 = rd32(r7);
    fr0 = rdf32(r6 + 0x24u);
    fr2 = rdf32(r6 + 0x0cu);
    fr3 = (f32)(s32)r2;
    fr2 = fr0 * fr3 + fr2;
    wrf32(sp + 0x18u, fr2);
    r2 = rd32(r7 + 0x04u);
    fr2 = rdf32(r6 + 0x10u);
    fr0 = rdf32(r6 + 0x28u);
    fr3 = (f32)(s32)r2;
    fr2 = fr0 * fr3 + fr2;
    wrf32(sp + 0x20u, fr2);
    r2 = rd32(r7 + 0x08u);
    r5 = sp + 0x38u;
    fr2 = rdf32(r6 + 0x14u);
    fr0 = rdf32(r6 + 0x2cu);
    r4 = r5 + 8u;
    fr3 = (f32)(s32)r2;
    fr4 = 0.0f;
    fr2 = fr0 * fr3 + fr2;
    wrf32(sp + 0xa0u, fr2);
    wrf32(r5, fr4);
    wrf32(r4, fr4);
    r4 = r4 - 4u;
    wrf32(r4, fr4);
    wr32(sp + 0x34u, r12);
    r6 = rd32(sp + 0x00u);
    r3 = r6 + 0x5cu;
    wr32(sp + 0x44u, r3);
    r3 = rd32(r6 + 0x40u);
    r5 = rd32(r6 + 0x3cu);
    r3 = r3 * r5;
    wr32(sp + 0x1cu, r3);
    r4 = rd32(sp + 0x04u);
    r8 = r3;
    r3 = rd32(sp + 0x04u);
    r4 = rd32(r4 + 8u);
    r2 = rd32(r3 + 4u);
    r8 = r8 * r4;
    r1 = r4;
    r5 = r5 * r2;
    wr32(sp + 0x24u, r5);
    wr32(sp + 0x10u, r4);
    r3 = rd32(sp + 0x04u);
    r2 = rd32(r3 + 0x14u);
    if ((s32)r1 >= (s32)r2) {
        return;
    }

    /* outer loop, LAB_8c043fe4 .. LAB_8c0440fc */
    for (;;) {
        fr3 = rdf32(sp + 0x20u);
        wrf32(sp + 0x9cu, fr3);
        r10 = rd32(rd32(sp + 0x04u) + 0x04u);
        r9 = rd32(sp + 0x24u);

        while ((s32)r10 < (s32)rd32(rd32(sp + 0x04u) + 0x10u)) {
            /* LAB_8c043ffa */
            fr3 = rdf32(sp + 0x18u);
            wrf32(sp + 0x98u, fr3);
            r12 = rd32(rd32(sp + 0x04u));

            while ((s32)r12 < (s32)rd32(rd32(sp + 0x04u) + 0x0cu)) {
                /* LAB_8c04400e */
                r4 = r12 + r8 + r9;
                r5 = ((r4 << 1) + r4) << 2;
                r5 = r5 + rd32(sp + 0x14u);
                r11 = r5 + 8u;
                r13 = rd32(r5 + 8u);

                wr32(sp + 0x48u, rd32(sp + 0x98u));
                wr32(sp + 0x4cu, rd32(sp + 0x9cu));
                r1 = rd32(sp + 0xa0u);
                wr32(sp + 0x50u, r1);

                if (r13 != 0u) {
                    /* LAB_8c044066 */
                    for (;;) {
                        if (rd32(r13 + 0x04u) == rd32(rd32(sp + 0x08u) + 0x04u)) {
                            TcArgs a = {0};

                            a.r[0] = sp + 0x44u;
                            a.r[1] = sp + 0x34u;
                            fill_stack_words(&a, sp);
                            ret = tc_call(rd32(sp + 0x0cu), &a);
                            if (ret == 0u) {
                                s0 = rd32(sp);
                                wr32(r13 + 0x08u, 0u);
                                wr32(r11, rd32(r13));
                                wr32(s0 + 0x58u, rd32(s0 + 0x58u) - 1u);
                            }
                            break;
                        }
                        r11 = r13;
                        r13 = rd32(r13);
                        if (r13 == 0u) {
                            break;
                        }
                    }
                }

                /* LAB_8c04409e */
                s0 = rd32(sp);
                r12 = r12 + 1u;
                fr3 = rdf32(s0 + 0x24u);
                fr2 = rdf32(sp + 0x98u);
                fr2 = fr2 + fr3;
                wrf32(sp + 0x98u, fr2);
            }

            /* LAB_8c0440b8 */
            s0 = rd32(sp);
            r10 = r10 + 1u;
            fr3 = rdf32(s0 + 0x28u);
            fr2 = rdf32(sp + 0x9cu);
            fr2 = fr2 + fr3;
            wrf32(sp + 0x9cu, fr2);
            r2 = rd32(s0 + 0x3cu);
            r9 = r9 + r2;
        }

        /* LAB_8c0440d8 */
        r1 = rd32(sp + 0x10u) + 1u;
        wr32(sp + 0x10u, r1);
        s0 = rd32(sp);
        fr3 = rdf32(s0 + 0x2cu);
        fr2 = rdf32(sp + 0xa0u);
        fr2 = fr2 + fr3;
        wrf32(sp + 0xa0u, fr2);
        r3 = rd32(sp + 0x1cu);
        r8 = r8 + r3;
        r1 = rd32(sp + 0x10u);
        r3 = rd32(rd32(sp + 0x04u) + 0x14u);
        if ((s32)r1 >= (s32)r3) {
            return;
        }
    }
}
