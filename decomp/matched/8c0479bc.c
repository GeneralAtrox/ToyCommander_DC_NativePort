#include "tc_rt.h"

/* Argument block for one call: r4..r7 and fr4 as given, and the eight frame words
 * at sp (@(0,r15)..@(28,r15)) as the callee's stack arguments. */
static TcArgs call_args(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    for (i = 1; i < 8; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    return a;
}

void fn_8c0479bc(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    /* r15 after the prologue: entry r15 0x8cffe000 minus 28 bytes of pushes and the
     * 184-byte frame. The frame is guest memory and is written exactly as the original does. */
    u32 sp = 0x8cffdf2cu;
    u32 p = sp + 116u;          /* stored at @r15 (sp+0) and used as a frame pointer */
    u32 r8 = param_3;
    u32 r9 = 0;
    u32 r10 = param_5;
    u32 r11 = 0;
    u32 r12 = 0;
    u32 r13 = 0;
    u32 t = 0;
    u32 u = 0;
    u32 ka = 0;
    u32 kc = 0;
    u32 kd = 0;
    u32 w = 0;
    u32 m = 0;
    u32 p2 = 0;
    u32 idx = 0;
    u32 r = 0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    TcArgs a;

    /* Float literal-pool constants that asm.txt does not annotate (mova + fmov.s loads).
     * Their values are not known from the listing; these are placeholders. */
    f32 c58 = 0.0f;   /* 0x8c047c58 */
    f32 b7c = 0.0f;   /* 0x8c047d7c */
    f32 c80 = 1.0f;   /* 0x8c047d80 */
    f32 d84 = 0.5f;   /* 0x8c047d84 */

    wr32(sp + 0x14, param_2);
    wr32(sp + 0x0c, param_4);
    fr3 = 0.0f;
    fr2 = rdf32(r10 + 4);
    if (!(fr2 > fr3)) {
        return;
    }

    /* 8c0479e4 */
    t = rd32(sp + 0x0c);
    wr32(sp + 0x08, t);
    r13 = t;
    fr4 = rdf32(r10 + 4);
    wr32(sp + 0x3c, sp + 140u);
    a = call_args(sp, sp + 140u, t, 0, 0, fr4);
    tc_call(0x8c034396u, &a);

    fr4 = rdf32(r10 + 4);
    a = call_args(sp, sp + 104u, 0, 0, 0, fr4);
    tc_call(0x8c0447d0u, &a);

    a = call_args(sp, sp + 160u, r13, sp + 104u, 0, fr4);
    tc_call(0x8c044840u, &a);

    a = call_args(sp, sp + 172u, r13, sp + 104u, 0, fr4);
    tc_call(0x8c044820u, &a);

    r9 = rd32(0x8c0c78a0u);
    r9 = rd32(r9 + 204u);
    wr32(sp + 0x38, r9 + 172u);

    fr3 = rdf32(r9 + 0x18);
    fr2 = rdf32(sp + 160u);
    if (!(fr3 > fr2)) {
        return;
    }
    fr3 = rdf32(r9 + 0x1c);
    fr2 = rdf32(sp + 164u);
    if (!(fr3 > fr2)) {
        return;
    }
    fr3 = rdf32(r9 + 0x20);
    fr2 = rdf32(sp + 168u);
    if (!(fr3 > fr2)) {
        return;
    }
    fr3 = rdf32(r9 + 0x0c);
    fr2 = rdf32(sp + 172u);
    if (!(fr2 > fr3)) {
        return;
    }
    fr3 = rdf32(r9 + 0x10);
    fr2 = rdf32(sp + 176u);
    if (!(fr2 > fr3)) {
        return;
    }
    fr3 = rdf32(r9 + 0x14);
    fr2 = rdf32(sp + 180u);
    if (!(fr2 > fr3)) {
        return;
    }

    wr32(sp + 0, p);
    a = call_args(sp, p, sp + 160u, 0, 0, fr4);
    tc_call(0x8c04494eu, &a);

    if (rd32(sp + 116u) == rd32(sp + 128u)) {
        return;
    }
    if (rd32(sp + 120u) == rd32(sp + 132u)) {
        return;
    }
    if (rd32(sp + 124u) == rd32(sp + 136u)) {
        return;
    }

    a = call_args(sp, 0, 0, 0, 0, fr4);
    tc_call(0x8c044860u, &a);

    /* 8c047ad6: products of the record counts */
    ka = rd32(r9 + 60u);
    t = rd32(r9 + 64u) * ka;
    wr32(sp + 0x18, t);
    u = rd32(p + 8u) * t;
    wr32(sp + 0x20, u);
    kd = rd32(p + 4u);
    kc = kd * ka;
    wr32(sp + 0x34, kc);
    wr32(sp + 0x1c, rd32(p + 8u));

    /* outer loop on F+0x1c */
    while ((s32)rd32(sp + 0x1c) < (s32)rd32(p + 0x14)) {
        wr32(sp + 0x28, rd32(sp + 0x34));
        wr32(sp + 0x24, rd32(p + 4u));

        while ((s32)rd32(sp + 0x24) < (s32)rd32(p + 0x10)) {
            wr32(sp + 0x10, rd32(p));

            while ((s32)rd32(sp + 0x10) < (s32)rd32(p + 0x0c)) {
                idx = rd32(sp + 0x10) + rd32(sp + 0x20) + rd32(sp + 0x28);

                for (r12 = rd32(rd32(sp + 0x38) + 12u * idx); r12 != 0; r12 = rd32(r12)) {
                    if (rd32(r12 + 8u) != 1u) {
                        continue;
                    }
                    r13 = rd32(r12 + 4u);
                    if (rd32(r13 + 108u) == rd32(r9)) {
                        continue;
                    }
                    wr32(r13 + 108u, rd32(r9));
                    if (rd32(r13 + 100u) & 2u) {
                        continue;
                    }
                    if (!(rd32(r13 + 100u) & 4u)) {
                        continue;
                    }

                    fr4 = 0.0f;
                    wr32(sp + 4, rd32(r13 + 264u));
                    a = call_args(sp, sp + 104u, 0, 0, 0, fr4);
                    tc_call(0x8c0447d0u, &a);

                    if (r13 != r8) {
                        a = call_args(sp, sp + 76u, rd32(sp + 0x3c), sp + 104u, rd32(sp + 4), fr4);
                        r = tc_call(0x8c05fcd4u, &a);
                        if (r == 0) {
                            continue;
                        }
                    }

                    /* 8c047bc0 */
                    p2 = rd32(sp + 0x14);
                    m = rd32(r13 + 268u);
                    wr32(m + 184u, rd32(p2 + 444u));

                    if (!(rd32(r13 + 100u) & 0x20u)) {
                        continue;
                    }

                    r11 = rd32(r13 + 264u);
                    wr32(sp + 0x2c, rd32(r13 + 268u));

                    if (r13 != r8) {
                        a = call_args(sp, sp + 104u, sp + 76u, rd32(sp + 8), 0, fr4);
                        tc_call(0x8c044840u, &a);

                        a = call_args(sp, sp + 104u, sp + 104u, 0, 0, fr4);
                        tc_call(0x8c061344u, &a);

                        a = call_args(sp, rd32(sp + 4), sp + 64u, rd32(sp + 8), sp + 104u, fr4);
                        fr4 = tc_callf(0x8c05ff2c, &a);
                    } else {
                        fr4 = 0.0f;
                    }

                    /* 8c047c1a */
                    fr3 = rdf32(r10 + 4);
                    if (fr4 > fr3) {
                        /* 8c047cb8 */
                        if (!(rd32(r13 + 100u) & 512u)) {
                            a = call_args(sp, r8, 10, 0, 0, fr4);
                            tc_call(0x8c049704u, &a);

                            a = call_args(sp, r13, rd32(rd32(sp + 0x14) + 444u), 0, 0, fr4);
                            tc_call(0x8c040482u, &a);

                            w = rd32(sp + 0x2c);
                            wr32(w + 256u, rd32(w + 256u) - 10u);
                            wr32(r13 + 100u, rd32(r13 + 100u) | 0x4000u);
                            wr32(r13 + 0u, rd32(0x8c0a76c4u));
                        }
                        /* 8c047cee */
                        fr4 = b7c;
                        wrf32(sp + 0x30, fr4);
                    } else {
                        /* 8c047c24 */
                        fr5 = c58;
                        fr3 = rdf32(r10 + 4);
                        if (fr5 > fr3) {
                            fr4 = 1.0f;
                            wrf32(sp + 0x30, fr4);
                        } else {
                            /* 8c047c5c */
                            fr5 = rdf32(r10 + 4);
                            fr3 = fr5;
                            fr3 = fr3 - fr4;
                            fr3 = fr3 / fr5;
                            wrf32(sp + 0x30, fr3);
                        }

                        /* 8c047c68 */
                        if (!(rd32(r13 + 100u) & 512u)) {
                            /* 8c047c70 */
                            t = rd32(r10);
                            fr2 = rdf32(sp + 0x30);
                            fr3 = (f32)(s32)t;
                            fr3 = fr3 * fr2;
                            t = (u32)sh4_ftrc(fr3);
                            wr32(sp + 4, t);

                            if ((s32)t > 0) {
                                /* 8c047c86 */
                                a = call_args(sp, r13, t, 0, 0, fr4);
                                tc_call(0x8c049704u, &a);

                                a = call_args(sp, r13, rd32(rd32(sp + 0x14) + 444u), 0, 0, fr4);
                                tc_call(0x8c040482u, &a);

                                w = rd32(sp + 0x2c);
                                wr32(w + 256u, rd32(w + 256u) - rd32(sp + 4));
                                wr32(r13 + 100u, rd32(r13 + 100u) | 0x4000u);
                                wr32(r13 + 0u, rd32(0x8c0a76c4u));
                            }
                        }
                    }

                    /* 8c047cf6 */
                    if (rd32(r11 + 276u) & 6u) {
                        continue;
                    }

                    /* 8c047d00 */
                    wr32(r13 + 104u, rd32(r13 + 104u) | 1u);
                    wr32(r11 + 276u, rd32(r11 + 276u) & 0xfffffffeu);

                    fr4 = c80;
                    fr3 = fr4;
                    fr4 = rdf32(sp + 0x30);
                    fr4 = fr4 * fr3;
                    fr3 = 0.0f;
                    if (!(fr4 > fr3)) {
                        continue;
                    }

                    /* 8c047d26 */
                    if (rd32(r13 + 100u) & 128u) {
                        if ((s32)rd32(rd32(r13 + 268u) + 324u) > 0) {
                            fr5 = d84;
                            fr4 = fr4 * fr5;
                        }
                    }

                    /* 8c047d42 */
                    if (r13 == r8) {
                        a = call_args(sp, sp + 104u, rd32(sp + 0x0c) + 12u, 0, 0, fr4);
                        tc_call(0x8c044806u, &a);

                        a = call_args(sp, r11, rd32(sp + 0x0c), sp + 104u, 0, fr4);
                        tc_call(0x8c05a90au, &a);
                    } else {
                        a = call_args(sp, sp + 104u, sp + 88u, 0, 0, fr4);
                        tc_call(0x8c044806u, &a);

                        a = call_args(sp, r11, sp + 76u, sp + 104u, 0, fr4);
                        tc_call(0x8c05a90au, &a);
                    }
                }

                wr32(sp + 0x10, rd32(sp + 0x10) + 1u);
            }

            wr32(sp + 0x24, rd32(sp + 0x24) + 1u);
            wr32(sp + 0x28, rd32(sp + 0x28) + rd32(r9 + 60u));
        }

        wr32(sp + 0x1c, rd32(sp + 0x1c) + 1u);
        wr32(sp + 0x20, rd32(sp + 0x20) + rd32(sp + 0x18));
    }
}
