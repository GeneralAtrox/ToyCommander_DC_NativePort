#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c02da80(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, arg_s0 = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = sh4_r(4);
    r5 = sh4_r(5);
    r6 = sh4_r(6);
    r7 = sh4_r(7);
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)arg_s0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    r15 -= 4u;
    wr32(r15, r13);
    r15 -= 4u;
    wr32(r15, r12);
    r15 -= 4u;
    wr32(r15, r11);
    r15 -= 4u;
    wr32(r15, r10);
    r15 -= 4u;
    wr32(r15, r9);
    r15 -= 4u;
    wr32(r15, r8);
    r15 -= 4u;
    wr32(r15, pr);
    r15 += 0xfffffe70u;
    r13 = 0x0u;
    t = rd32(0x8c0a5ae0u) == 0;
    r12 = r13;
    if (!t && rd32(0x8c0a5ae4u) != 0) {
        sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c0286e8u, &a);
        r4 = 0x160u;
        r7 = 0x0u;
        r6 = 0x0u;
        r5 = 0x0u;
        r4 += r15;
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7);
        a.r[0] = r4;
        a.r[1] = 0x0u;
        a.r[2] = 0x0u;
        a.r[3] = 0x0u;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c0624b6u, &a);
        r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
        r4 = 0x184u;
        fr4 = 0.0f;
        r4 += r15;
        sh4_set_r(4, r4);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c028528u, &a);
        r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
        r4 = 0x154u;
        fr3 = rdf32(0x8c02db98u);
        r0 = 0x18cu;
        wrf32(r0 + r15, fr3);
        fr4 = 1.0f;
        r4 += r15;
        sh4_set_r(4, r4);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c028528u, &a);
        fr5 = rdf32(0x8c02db9cu);
        r5 = 0x160u + r15;
        r6 = 0x80000004u;
        r4 = r15;
        r7 = 0x154u + r15;
        fr4 = rdf32(0x8c02dba0u);
        fr6 = 1.0f;
        fr7 = 1.0f;
        r4 += 84u;
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0x80000004u;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.s[0] = 0;
        r0 = tc_call(0x8c028660u, &a);
        r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
        r4 = r15;
        r4 += 84u;
        sh4_set_r(4, r4);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c053f18u, &a);
        r4 = sh4_r(4);
        r5 = 0x0u;
        r15 -= 4u;
        wr32(r15, 0xfa0u);
        fpul = (u32)sh4_ftrc(rdf32(0x8c0fc434u));
        fr3 = rdf32(0x8c0fc430u);
        r7 = fpul;
        fpul = (u32)sh4_ftrc(fr3);
        r6 = fpul;
        r4 = r5;
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7);
        arg_s0 = rd32(r15);
        a.r[0] = 0x0u;
        a.r[1] = 0x0u;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.s[0] = arg_s0;
        r0 = tc_call(0x8c0299a4u, &a);
        r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7);
        r15 += 4u;
        r4 = r15;
        fr4 = 0.0f;
        r4 += 72u;
        sh4_set_r(4, r4);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c028528u, &a);
        r6 = 0x7fffu;
        r7 = 0x0u;
        fr4 = rdf32(0x8c02db98u);
        r4 = r15;
        r5 = 0x0u;
        r4 += 72u;
        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7);
        a.r[0] = r4;
        a.r[1] = 0x0u;
        a.r[2] = 0x7fffu;
        a.r[3] = 0x0u;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.s[0] = 0;
        r0 = tc_call(0x8c061180u, &a);
        r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r12 = sh4_r(12); r13 = sh4_r(13);
        r10 = 0x8c0ce62cu;
        r2 = 0x8c0a5ae0u;
        r0 = rd32(0x8c0ce62cu);
        t = r0 == 0x1u;
        r4 = rd32(r2);
        if (t || r0 == 0x3u || r0 == 0x4u || r0 == 0x5u || r0 == 0x6u || r0 == 0x9u) {
            r3 = 0x8c0a5ae4u;
            r13 = rd32(r3);
        } else if (r0 == 0x2u) {
            r13 = r4;
        } else if (r0 == 0x7u || r0 == 0x8u) {
            r13 = r4;
            r12 = rd32(0x8c0a5ae8u);
        }
        if (r13 != 0) {
            t = r13 == 0;
            r9 = r15;
            r9 += 36u;
            if (!t) {
                r2 = rd32(r13);
                r3 = rd32(r13 + 4u);
                wr32(r9, r2);
                wr32(r9 + 4u, r3);
                r2 = rd32(r13 + 8u);
                r3 = rd32(r13 + 12u);
                wr32(r9 + 8u, r2);
                wr32(r9 + 12u, r3);
                r2 = rd32(r13 + 16u);
                r3 = rd32(r13 + 20u);
                wr32(r9 + 16u, r2);
                wr32(r9 + 20u, r3);
                r2 = rd32(r13 + 24u);
                r3 = rd32(r13 + 28u);
                wr32(r9 + 24u, r2);
                wr32(r9 + 28u, r3);
                wr32(r9 + 32u, rd32(r13 + 32u));
            }
            if (r12 != 0) {
                r1 = rd32(r12);
                r3 = rd32(r12 + 4u);
                wr32(r15, r1);
                wr32(r15 + 4u, r3);
                r1 = rd32(r12 + 8u);
                r3 = rd32(r12 + 12u);
                wr32(r15 + 8u, r1);
                wr32(r15 + 12u, r3);
                r1 = rd32(r12 + 16u);
                r3 = rd32(r12 + 20u);
                wr32(r15 + 16u, r1);
                wr32(r15 + 20u, r3);
                r1 = rd32(r12 + 24u);
                r3 = rd32(r12 + 28u);
                wr32(r15 + 24u, r1);
                wr32(r15 + 28u, r3);
                wr32(r15 + 32u, rd32(r12 + 32u));
            }
            r0 = rd32(r10);
            r11 = 0x8c0a76c4u;
            if (r0 != 0x8u) {
                r5 = rd32(r11);
                r4 = r13;
                sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r13;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.s[0] = 0;
                r0 = tc_call(0x8c05078cu, &a);
                r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                wr32(0x8c0d35d8u, r0);
            }
            if (rd32(r10) == 0x7u && r12 != 0) {
                r5 = rd32(r11);
                r4 = r12;
                sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r12;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.s[0] = 0;
                r0 = tc_call(0x8c05078cu, &a);
                r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            }
            r4 = 0x1u;
            r8 = 0x8c0ce60cu;
            if ((rd32(0x8c0d35d8u) & 0x1u) != 0) {
                t = rd32(r10) == 0x8u;
                r3 = 0x9u;
                if (!t) {
                    wr32(r10, (rd32(r10) + 1u));
                }
                if ((s32)rd32(r10) > (s32)r3) {
                    wr32(r10, r4);
                }
                r0 = rd32(r10);
                r2 = 0x8c0a5ae0u;
                r4 = rd32(0x8c0a5ae4u);
                t = r0 == 0x1u;
                r5 = rd32(r2);
                do {
                    if (t) {
                        r13 = r4;
                        if (r4 != 0) {
                            r0 = rd32(r13);
                            r1 = rd32(r13 + 4u);
                            wr32(r9, r0);
                            wr32(r9 + 4u, r1);
                            r0 = rd32(r13 + 8u);
                            r1 = rd32(r13 + 12u);
                            wr32(r9 + 8u, r0);
                            wr32(r9 + 12u, r1);
                            r0 = rd32(r13 + 16u);
                            r1 = rd32(r13 + 20u);
                            wr32(r9 + 16u, r0);
                            wr32(r9 + 20u, r1);
                            r0 = rd32(r13 + 24u);
                            r1 = rd32(r13 + 28u);
                            wr32(r9 + 24u, r0);
                            wr32(r9 + 28u, r1);
                            wr32(r9 + 32u, rd32(r13 + 32u));
                        }
                        r7 = rd32(r11);
                        r6 = rd32(r8);
                    } else {
                        if (r0 == 0x2u) {
                            r13 = r5;
                            if (r5 != 0) {
                                r0 = rd32(r13);
                                r1 = rd32(r13 + 4u);
                                wr32(r9, r0);
                                wr32(r9 + 4u, r1);
                                r0 = rd32(r13 + 8u);
                                r1 = rd32(r13 + 12u);
                                wr32(r9 + 8u, r0);
                                wr32(r9 + 12u, r1);
                                r0 = rd32(r13 + 16u);
                                r1 = rd32(r13 + 20u);
                                wr32(r9 + 16u, r0);
                                wr32(r9 + 20u, r1);
                                r0 = rd32(r13 + 24u);
                                r1 = rd32(r13 + 28u);
                                wr32(r9 + 24u, r0);
                                wr32(r9 + 28u, r1);
                                wr32(r9 + 32u, rd32(r13 + 32u));
                            }
                            r5 = 0x8c0cdcd4u;
                            r7 = rd32(r11);
                            r6 = rd32(0x8c0ce624u);
                            r4 = r13;
                            sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r13;
                            a.r[1] = 0x8c0cdcd4u;
                            a.r[2] = r6;
                            a.r[3] = r7;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.fr[2] = 0;
                            a.fr[3] = 0;
                            a.s[0] = 0;
                            r0 = tc_call(0x8c0286f8u, &a);
                            r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            break;
                        }
                        if (r0 == 0x3u) {
                            r13 = r4;
                            if (r4 != 0) {
                                r0 = rd32(r13);
                                r1 = rd32(r13 + 4u);
                                wr32(r9, r0);
                                wr32(r9 + 4u, r1);
                                r0 = rd32(r13 + 8u);
                                r1 = rd32(r13 + 12u);
                                wr32(r9 + 8u, r0);
                                wr32(r9 + 12u, r1);
                                r0 = rd32(r13 + 16u);
                                r1 = rd32(r13 + 20u);
                                wr32(r9 + 16u, r0);
                                wr32(r9 + 20u, r1);
                                r0 = rd32(r13 + 24u);
                                r1 = rd32(r13 + 28u);
                                wr32(r9 + 24u, r0);
                                wr32(r9 + 28u, r1);
                                wr32(r9 + 32u, rd32(r13 + 32u));
                            }
                            r7 = rd32(r11);
                            r6 = rd32(r8 + 4u);
                        } else if (r0 == 0x4u) {
                            r13 = r4;
                            if (r4 != 0) {
                                r0 = rd32(r13);
                                r1 = rd32(r13 + 4u);
                                wr32(r9, r0);
                                wr32(r9 + 4u, r1);
                                r0 = rd32(r13 + 8u);
                                r1 = rd32(r13 + 12u);
                                wr32(r9 + 8u, r0);
                                wr32(r9 + 12u, r1);
                                r0 = rd32(r13 + 16u);
                                r1 = rd32(r13 + 20u);
                                wr32(r9 + 16u, r0);
                                wr32(r9 + 20u, r1);
                                r0 = rd32(r13 + 24u);
                                r1 = rd32(r13 + 28u);
                                wr32(r9 + 24u, r0);
                                wr32(r9 + 28u, r1);
                                wr32(r9 + 32u, rd32(r13 + 32u));
                            }
                            r7 = rd32(r11);
                            r6 = rd32(r8 + 8u);
                        } else if (r0 == 0x5u) {
                            r13 = r4;
                            if (r4 != 0) {
                                r0 = rd32(r13);
                                r1 = rd32(r13 + 4u);
                                wr32(r9, r0);
                                wr32(r9 + 4u, r1);
                                r0 = rd32(r13 + 8u);
                                r1 = rd32(r13 + 12u);
                                wr32(r9 + 8u, r0);
                                wr32(r9 + 12u, r1);
                                r0 = rd32(r13 + 16u);
                                r1 = rd32(r13 + 20u);
                                wr32(r9 + 16u, r0);
                                wr32(r9 + 20u, r1);
                                r0 = rd32(r13 + 24u);
                                r1 = rd32(r13 + 28u);
                                wr32(r9 + 24u, r0);
                                wr32(r9 + 28u, r1);
                                wr32(r9 + 32u, rd32(r13 + 32u));
                            }
                            r7 = rd32(r11);
                            r6 = rd32(r8 + 12u);
                        } else if (r0 != 0x6u) {
                            if (r0 == 0x7u) {
                                r13 = r5;
                                if (r5 != 0) {
                                    r0 = rd32(r13);
                                    r1 = rd32(r13 + 4u);
                                    wr32(r9, r0);
                                    wr32(r9 + 4u, r1);
                                    r0 = rd32(r13 + 8u);
                                    r1 = rd32(r13 + 12u);
                                    wr32(r9 + 8u, r0);
                                    wr32(r9 + 12u, r1);
                                    r0 = rd32(r13 + 16u);
                                    r1 = rd32(r13 + 20u);
                                    wr32(r9 + 16u, r0);
                                    wr32(r9 + 20u, r1);
                                    r0 = rd32(r13 + 24u);
                                    r1 = rd32(r13 + 28u);
                                    wr32(r9 + 24u, r0);
                                    wr32(r9 + 28u, r1);
                                    wr32(r9 + 32u, rd32(r13 + 32u));
                                }
                                r5 = 0x8c0cdcd4u;
                                r7 = rd32(r11);
                                r6 = rd32(0x8c0ce628u);
                                r4 = r13;
                                sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                a.r[0] = r13;
                                a.r[1] = 0x8c0cdcd4u;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                a.fr[2] = 0;
                                a.fr[3] = 0;
                                a.s[0] = 0;
                                r0 = tc_call(0x8c0286f8u, &a);
                                r4 = sh4_r(4); r11 = sh4_r(11);
                                r12 = rd32(0x8c0a5ae8u);
                                if (r12 != 0) {
                                    r2 = rd32(r12);
                                    r0 = rd32(r12 + 4u);
                                    wr32(r15, r2);
                                    wr32(r15 + 4u, r0);
                                    r2 = rd32(r12 + 8u);
                                    r0 = rd32(r12 + 12u);
                                    wr32(r15 + 8u, r2);
                                    wr32(r15 + 12u, r0);
                                    r2 = rd32(r12 + 16u);
                                    r0 = rd32(r12 + 20u);
                                    wr32(r15 + 16u, r2);
                                    wr32(r15 + 20u, r0);
                                    r2 = rd32(r12 + 24u);
                                    r0 = rd32(r12 + 28u);
                                    wr32(r15 + 24u, r2);
                                    wr32(r15 + 28u, r0);
                                    wr32(r15 + 32u, rd32(r12 + 32u));
                                }
                                r5 = 0x8c0ce634u;
                                r7 = rd32(r11);
                                r6 = rd32(0x8c0ce630u);
                                r4 = r12;
                                sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(12, r12);
                                a.r[0] = r12;
                                a.r[1] = 0x8c0ce634u;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                a.fr[2] = 0;
                                a.fr[3] = 0;
                                a.s[0] = 0;
                                r0 = tc_call(0x8c0286f8u, &a);
                                r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                r2 = 0x8c0a6114u;
                                r3 = 0x0u;
                                wr32(r2, r3);
                                break;
                            }
                            if (r0 == 0x8u) {
                                r13 = r5;
                                if (r5 != 0) {
                                    r1 = rd32(r13);
                                    r0 = rd32(r13 + 4u);
                                    wr32(r9, r1);
                                    wr32(r9 + 4u, r0);
                                    r1 = rd32(r13 + 8u);
                                    r0 = rd32(r13 + 12u);
                                    wr32(r9 + 8u, r1);
                                    wr32(r9 + 12u, r0);
                                    r1 = rd32(r13 + 16u);
                                    r0 = rd32(r13 + 20u);
                                    wr32(r9 + 16u, r1);
                                    wr32(r9 + 20u, r0);
                                    r1 = rd32(r13 + 24u);
                                    r0 = rd32(r13 + 28u);
                                    wr32(r9 + 24u, r1);
                                    wr32(r9 + 28u, r0);
                                    wr32(r9 + 32u, rd32(r13 + 32u));
                                }
                                r12 = rd32(0x8c0a5ae8u);
                                if (r12 != 0) {
                                    r2 = rd32(r12);
                                    r0 = rd32(r12 + 4u);
                                    wr32(r15, r2);
                                    wr32(r15 + 4u, r0);
                                    r2 = rd32(r12 + 8u);
                                    r0 = rd32(r12 + 12u);
                                    wr32(r15 + 8u, r2);
                                    wr32(r15 + 12u, r0);
                                    r2 = rd32(r12 + 16u);
                                    r0 = rd32(r12 + 20u);
                                    wr32(r15 + 16u, r2);
                                    wr32(r15 + 20u, r0);
                                    r2 = rd32(r12 + 24u);
                                    r0 = rd32(r12 + 28u);
                                    wr32(r15 + 24u, r2);
                                    wr32(r15 + 28u, r0);
                                    wr32(r15 + 32u, rd32(r12 + 32u));
                                }
                                if (rd32(0x8c0a6114u) != 0) break;
                                r1 = rd32(r11) + 0xbb8u;
                                r4 = 0x8c0d3598u;
                                wr32(0x8c0a6114u, r1);
                                r5 = 0x34u;
                                sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                a.r[0] = 0x8c0d3598u;
                                a.r[1] = 0x34u;
                                a.r[2] = r6;
                                a.r[3] = r7;
                                a.fr[0] = 0;
                                a.fr[1] = 0;
                                a.fr[2] = 0;
                                a.fr[3] = 0;
                                a.s[0] = 0;
                                r0 = tc_call(0x8c04eed8u, &a);
                                r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                r3 = 0x8c0d3598u;
                                r2 = 0x1bu;
                                wr32(r3, r2);
                                break;
                            }
                            if (r0 != 0x9u) break;
                            wr32(0x8c0a6114u, 0x0u);
                            r13 = rd32(0x8c0a5ae4u);
                            if (r13 != 0) {
                                r0 = rd32(r13);
                                r2 = rd32(r13 + 4u);
                                wr32(r9, r0);
                                wr32(r9 + 4u, r2);
                                r0 = rd32(r13 + 8u);
                                r2 = rd32(r13 + 12u);
                                wr32(r9 + 8u, r0);
                                wr32(r9 + 12u, r2);
                                r0 = rd32(r13 + 16u);
                                r2 = rd32(r13 + 20u);
                                wr32(r9 + 16u, r0);
                                wr32(r9 + 20u, r2);
                                r0 = rd32(r13 + 24u);
                                r2 = rd32(r13 + 28u);
                                wr32(r9 + 24u, r0);
                                wr32(r9 + 28u, r2);
                                wr32(r9 + 32u, rd32(r13 + 32u));
                            }
                            r6 = rd32(r8 + 20u);
                            r7 = rd32(r11);
                        } else {
                            r13 = r4;
                            if (r4 != 0) {
                                r0 = rd32(r13);
                                r1 = rd32(r13 + 4u);
                                wr32(r9, r0);
                                wr32(r9 + 4u, r1);
                                r0 = rd32(r13 + 8u);
                                r1 = rd32(r13 + 12u);
                                wr32(r9 + 8u, r0);
                                wr32(r9 + 12u, r1);
                                r0 = rd32(r13 + 16u);
                                r1 = rd32(r13 + 20u);
                                wr32(r9 + 16u, r0);
                                wr32(r9 + 20u, r1);
                                r0 = rd32(r13 + 24u);
                                r1 = rd32(r13 + 28u);
                                wr32(r9 + 24u, r0);
                                wr32(r9 + 28u, r1);
                                wr32(r9 + 32u, rd32(r13 + 32u));
                            }
                            r7 = rd32(r11);
                            r6 = rd32(r8 + 16u);
                        }
                    }
                    r5 = 0x8c0cdcd4u;
                    r4 = r13;
                    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r13;
                    a.r[1] = 0x8c0cdcd4u;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.s[0] = 0;
                    r0 = tc_call(0x8c0286f8u, &a);
                    r4 = sh4_r(4); r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                } while (0);
                fr5 = rdf32(0x8c02e01cu);
                t = r13 == 0;
                r0 = 0x8c02e020u;
                fr4 = rdf32(r0);
                if (!t) {
                    r0 = 0x24u;
                    fr3 = 0.0f;
                    wrf32(r0 + r13, fr4);
                    r0 = 0x28u;
                    wrf32(r0 + r13, fr5);
                    r0 = 0x2cu;
                    wrf32(r0 + r13, fr3);
                }
                if (r12 != 0) {
                    r0 = 0x24u;
                    fr3 = 0.0f;
                    wrf32(r0 + r12, fr4);
                    r0 = 0x28u;
                    wrf32(r0 + r12, fr5);
                    r0 = 0x2cu;
                    wrf32(r0 + r12, fr3);
                }
            }
            if (r13 != 0) {
                if (rd32(r10) != 0x8u) {
                    r5 = rd32(0x8c0cdd18u) + 8u;
                    r4 = r13;
                    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r13;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.s[0] = 0;
                    r0 = tc_call(0x8c028f6au, &a);
                    r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                }
                r0 = rd32(r10);
                t = r0 == 0x7u;
                r4 = r0;
                if (!t || r12 == 0) {
                    if (r4 == 0x8u && r12 != 0) {
                        wr32(0x8c0fc3a8u, 0x8c0d3598u);
                        r2 = rd32(0x8c0a6114u);
                        r1 = rd32(r11);
                        r4 = 0x8c0fc3acu;
                        if (r1 >= r2) {
                            r5 = 0x8c0cdcd4u;
                            fr3 = 1.0f;
                            wrf32(r4, fr3);
                            wr32(r10, (rd32(r10) + 1u));
                            r6 = rd32(r8 + 20u);
                            r7 = rd32(r11);
                            r13 = rd32(0x8c0a5ae4u);
                            r4 = r13;
                            sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r13;
                            a.r[1] = 0x8c0cdcd4u;
                            a.r[2] = r6;
                            a.r[3] = r7;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.fr[2] = 0;
                            a.fr[3] = 0;
                            a.s[0] = 0;
                            r0 = tc_call(0x8c0286f8u, &a);
                            r4 = sh4_r(4); r6 = sh4_r(6); r7 = sh4_r(7); r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        } else {
                            r3 = rd32(r11);
                            r2 -= r3;
                            fpul = r2;
                            t = (s32)r2 >= 0;
                            fr3 = (f32)(s32)fpul;
                            if (!t) {
                                fr3 = fr3 + u2f(0x4f800000u);
                            }
                            fr2 = (1.0f) - (fr3 * rdf32(0x8c02e040u));
                            wrf32(r4, fr2);
                        }
                        r5 = rd32(0x8c0ce678u) + 8u;
                        r4 = r12;
                        sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r12;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = r7;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.s[0] = 0;
                        r0 = tc_call(0x8c028f6au, &a);
                        r4 = sh4_r(4); r5 = sh4_r(5); r9 = sh4_r(9); r12 = sh4_r(12); r13 = sh4_r(13);
                        wr32(0x8c0fc3a8u, 0x0u);
                    }
                } else {
                    r5 = rd32(0x8c0ce678u) + 8u;
                    r4 = r12;
                    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r12;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.s[0] = 0;
                    r0 = tc_call(0x8c028f6au, &a);
                    r4 = sh4_r(4); r5 = sh4_r(5); r9 = sh4_r(9); r12 = sh4_r(12); r13 = sh4_r(13);
                }
                if (r13 != 0) {
                    r0 = rd32(r9);
                    r1 = rd32(r9 + 4u);
                    wr32(r13, r0);
                    wr32(r13 + 4u, r1);
                    r0 = rd32(r9 + 8u);
                    r1 = rd32(r9 + 12u);
                    wr32(r13 + 8u, r0);
                    wr32(r13 + 12u, r1);
                    r0 = rd32(r9 + 16u);
                    r1 = rd32(r9 + 20u);
                    wr32(r13 + 16u, r0);
                    wr32(r13 + 20u, r1);
                    r0 = rd32(r9 + 24u);
                    r1 = rd32(r9 + 28u);
                    wr32(r13 + 24u, r0);
                    wr32(r13 + 28u, r1);
                    wr32(r13 + 32u, rd32(r9 + 32u));
                }
                if (r12 != 0) {
                    r3 = rd32(r15);
                    r1 = rd32(r15 + 4u);
                    wr32(r12, r3);
                    wr32(r12 + 4u, r1);
                    r3 = rd32(r15 + 8u);
                    r1 = rd32(r15 + 12u);
                    wr32(r12 + 8u, r3);
                    wr32(r12 + 12u, r1);
                    r3 = rd32(r15 + 16u);
                    r1 = rd32(r15 + 20u);
                    wr32(r12 + 16u, r3);
                    wr32(r12 + 20u, r1);
                    r3 = rd32(r15 + 24u);
                    r1 = rd32(r15 + 28u);
                    wr32(r12 + 24u, r3);
                    wr32(r12 + 28u, r1);
                    wr32(r12 + 32u, rd32(r15 + 32u));
                }
            }
        }
    }
    r15 += 0x190u;
    pr = rd32(r15); r15 += 4u;
    r8 = rd32(r15);
    r15 += 4u;
    r9 = rd32(r15);
    r15 += 4u;
    r10 = rd32(r15);
    r15 += 4u;
    r11 = rd32(r15);
    r15 += 4u;
    r12 = rd32(r15);
    r15 += 4u;
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
