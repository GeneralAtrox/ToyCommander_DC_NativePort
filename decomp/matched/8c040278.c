#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c040278(s32 param_r4, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c040278  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04027a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c04027c  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c04027e  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c040280  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c040282  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c040284  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c040286  add #-60,r15 */
    r15 -= 60u;
    /* 8c040288  mov.l @(0x8c040320),r2 */
    /* 8c04028a  mov #8,r0 */
    r0 = 0x8u;
    /* 8c04028c  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c04028e  mov.w @(0x8c040312),r0 */
    /* 8c040290  fmov.s fr5,@r15 */
    wrf32(r15, fr5);
    /* 8c040292  mov.l @r2,r3 */
    /* 8c040294  mov.l @(r0,r3),r1 */
    /* 8c040296  tst r1,r1 */
    t = rd32(rd32(0x8c0c78a0u) + 0x230u) == 0;
    /* 8c040298  bt/s 0x8c0402d2; 8c04029a  mov r4,r12 */
    r12 = r4;
    /* 8c04029c  mov.w @(0x8c040314),r0 */
    /* 8c04029e  mov.l @(r0,r12),r3 */
    /* 8c0402a0  tst r3,r3 */
    /* 8c0402a2  bt 0x8c0402d2 */
    if (t || rd32(r12 + 0x84u) == 0) {
        /* 8c0402d2  bra 0x8c040408; 8c0402d4  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c0402a4  mov.l @(0x8c040324),r3 */
        /* 8c0402a6  mov r12,r4 */
        r4 = r12;
        /* 8c0402a8  jsr @r3; 8c0402aa  add #12,r4 */
        r4 += 12u;
        sh4_set_r(12, r12);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        r0 = tc_call(0x8c060f04u, &a);
        r12 = sh4_r(12);
        /* 8c0402ac  mov.l @(0x8c040328),r2 */
        /* 8c0402ae  mov.w @(0x8c040316),r4 */
        r4 = 0x184u;
        /* 8c0402b0  jsr @r2; 8c0402b2  add r12,r4 */
        r4 += r12;
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        r0 = tc_call(0x8c0610f6u, &a);
        r12 = sh4_r(12);
        /* 8c0402b4  mov.w @(0x8c040318),r6 */
        /* 8c0402b6  mov r15,r4 */
        r4 = r15;
        /* 8c0402b8  mov.l @(0x8c040330),r5 */
        /* 8c0402ba  mov.l @(0x8c04032c),r9 */
        r9 = 0x8c063198u;
        /* 8c0402bc  add r12,r6 */
        r6 = 0x13cu + r12;
        /* 8c0402be  jsr @r9; 8c0402c0  add #32,r4 */
        r4 += 32u;
        sh4_set_r(9, r9);
        a.r[0] = r4;
        a.r[1] = 0x8c0fd58cu;
        a.r[2] = r6;
        r0 = tc_call(0x8c063198u, &a);
        /* 8c0402c2  mov r15,r5 */
        /* 8c0402c4  mov.l @(0x8c040334),r8 */
        r8 = 0x8c061f60u;
        /* 8c0402c6  mov r15,r4 */
        r4 = r15;
        /* 8c0402c8  add #32,r5 */
        r5 = r15 + 32u;
        /* 8c0402ca  jsr @r8; 8c0402cc  add #44,r4 */
        r4 += 44u;
        sh4_set_r(8, r8);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        r0 = tc_call(0x8c061f60u, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c0402ce  tst r0,r0 */
        /* 8c0402d0  bf 0x8c0402d6 */
        if (r0 != 0) {
            /* 8c0402d6  mov.w @(0x8c040314),r0 */
            /* 8c0402d8  mov #0,r2 */
            /* 8c0402da  mov.l @(r0,r12),r4 */
            /* 8c0402dc  mov.w @(0x8c04031a),r0 */
            /* 8c0402de  mov.l @(r0,r4),r4 */
            /* 8c0402e0  add #24,r0 */
            /* 8c0402e2  mov.l @(r0,r4),r3 */
            /* 8c0402e4  mov #8,r0 */
            /* 8c0402e6  mov.l r3,@(16,r15) */
            wr32(r15 + 16u, rd32(rd32(rd32(r12 + 0x84u) + 0x10cu) + 0x124u));
            /* 8c0402e8  mov.l @(0x8c040320),r3 */
            /* 8c0402ea  mov.l r2,@(24,r15) */
            wr32(r15 + 24u, 0x0u);
            /* 8c0402ec  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x8u);
            /* 8c0402ee  mov #28,r0 */
            r0 = 0x1cu;
            /* 8c0402f0  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c0402f2  mov #48,r0 */
            /* 8c0402f4  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x30u);
            /* 8c0402f6  mov #20,r0 */
            r0 = 0x14u;
            /* 8c0402f8  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c0402fa  mov #52,r0 */
            /* 8c0402fc  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x34u);
            /* 8c0402fe  mov #12,r0 */
            r0 = 0xcu;
            /* 8c040300  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c040302  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c040304  mov.w @(0x8c04031c),r0 */
            r0 = 0x228u;
            /* 8c040306  fmov fr3,fr2 */
            /* 8c040308  fmul fr3,fr2 */
            fr2 = fr3 * fr3;
            /* 8c04030a  fmov.s fr2,@r15 */
            wrf32(r15, fr2);
            /* 8c04030c  mov.l @r3,r13 */
            r13 = rd32(0x8c0c78a0u);
            /* 8c04030e  bra 0x8c040402; 8c040310  mov.l @(r0,r13),r13 */
            r13 = rd32(r0 + r13);
            while (r13 != 0) {
                /* 8c040402  tst r13,r13 */
                /* 8c040404  bf 0x8c040338 */
                /* 8c040338  mov.w @(0x8c040440),r0 */
                /* 8c04033a  mov #2,r4 */
                /* 8c04033c  mov.l @(r0,r13),r10 */
                r10 = rd32(r13 + 0x10cu);
                /* 8c04033e  mov #100,r0 */
                r0 = 0x64u;
                /* 8c040340  mov.l @(r0,r13),r3 */
                /* 8c040342  tst r4,r3 */
                /* 8c040344  bf 0x8c0403fe */
                /* 8c040346  mov.l @(r0,r13),r3 */
                /* 8c040348  mov #4,r4 */
                /* 8c04034a  tst r4,r3 */
                /* 8c04034c  bt 0x8c0403fe */
                if ((rd32(r13 + 0x64u) & 0x2u) == 0 && (rd32(r0 + r13) & 0x4u) != 0) {
                    /* 8c04034e  mov.w @(0x8c040442),r0 */
                    /* 8c040350  mov.l @(r0,r13),r11 */
                    r11 = rd32(r13 + 0x108u);
                    /* 8c040352  mov.w @(0x8c040444),r0 */
                    /* 8c040354  mov.l @(r0,r12),r3 */
                    /* 8c040356  cmp/eq r13,r3 */
                    /* 8c040358  bt 0x8c0403fe */
                    /* 8c04035a  mov.w @(0x8c040446),r0 */
                    /* 8c04035c  mov.l @(r0,r10),r1 */
                    /* 8c04035e  tst r1,r1 */
                    /* 8c040360  bt 0x8c0403fe */
                    /* 8c040362  mov.w @(0x8c040448),r0 */
                    /* 8c040364  mov.l @(16,r15),r1 */
                    /* 8c040366  mov.l @(r0,r10),r2 */
                    /* 8c040368  cmp/eq r2,r1 */
                    /* 8c04036a  bt 0x8c0403fe */
                    if (rd32(r12 + 0x84u) != r13 && rd32(r10 + 0x12cu) != 0 && rd32(r15 + 16u) != rd32(r10 + 0x124u)) {
                        /* 8c04036c  mov.w @(0x8c04044a),r5 */
                        /* 8c04036e  mov r11,r6 */
                        /* 8c040370  mov.l @(0x8c040454),r2 */
                        /* 8c040372  mov r15,r4 */
                        r4 = r15;
                        /* 8c040374  add #36,r6 */
                        r6 = r11 + 36u;
                        /* 8c040376  add r12,r5 */
                        r5 = 0x130u + r12;
                        /* 8c040378  jsr @r2; 8c04037a  add #32,r4 */
                        r4 += 32u;
                        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        r0 = tc_call(0x8c03d0e0u, &a);
                        /* 8c04037c  mov.l @(0x8c040458),r3 */
                        /* 8c04037e  mov r15,r4 */
                        r4 = r15;
                        /* 8c040380  jsr @r3; 8c040382  add #32,r4 */
                        r4 += 32u;
                        a.r[0] = r4;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        r0 = tc_call(0x8c0612e4u, &a);
                        fr0 = u2f(r0);
                        r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
                        /* 8c040384  fmov.s @r15,fr3 */
                        /* 8c040386  fcmp/gt fr0,fr3 */
                        /* 8c040388  bf 0x8c0403fe */
                        if (rdf32(r15) > fr0) {
                            /* 8c04038a  mov.l @(0x8c04045c),r5 */
                            /* 8c04038c  mov r11,r6 */
                            /* 8c04038e  mov r15,r4 */
                            r4 = r15;
                            /* 8c040390  add #36,r6 */
                            r6 = r11 + 36u;
                            /* 8c040392  jsr @r9; 8c040394  add #32,r4 */
                            r4 += 32u;
                            a.r[0] = r4;
                            a.r[1] = 0x8c0fd58cu;
                            a.r[2] = r6;
                            r0 = tc_call(r9, &a);
                            r8 = sh4_r(8);
                            /* 8c040396  mov r15,r5 */
                            /* 8c040398  mov r15,r4 */
                            r4 = r15;
                            /* 8c04039a  add #32,r5 */
                            r5 = r15 + 32u;
                            /* 8c04039c  jsr @r8; 8c04039e  add #44,r4 */
                            r4 += 44u;
                            a.r[0] = r4;
                            a.r[1] = r5;
                            a.r[2] = r6;
                            r0 = tc_call(r8, &a);
                            r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
                            /* 8c0403a0  tst r0,r0 */
                            /* 8c0403a2  bt 0x8c0403fe */
                            if (r0 != 0) {
                                /* 8c0403a4  mov #48,r0 */
                                /* 8c0403a6  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0x30u);
                                /* 8c0403a8  mov #20,r0 */
                                /* 8c0403aa  fmov.s @(r0,r15),fr2 */
                                fr2 = rdf32(r15 + 0x14u);
                                /* 8c0403ac  mov #48,r0 */
                                r0 = 0x30u;
                                /* 8c0403ae  fsub fr3,fr2 */
                                fr2 = fr2 - fr3;
                                /* 8c0403b0  fmov.s fr2,@(r0,r15) */
                                wrf32(r0 + r15, fr2);
                                /* 8c0403b2  mov #52,r0 */
                                /* 8c0403b4  fmov.s @(r0,r15),fr3 */
                                fr3 = rdf32(r15 + 0x34u);
                                /* 8c0403b6  mov #12,r0 */
                                /* 8c0403b8  fmov.s @(r0,r15),fr2 */
                                fr2 = rdf32(r15 + 0xcu);
                                /* 8c0403ba  mov #52,r0 */
                                r0 = 0x34u;
                                /* 8c0403bc  fsub fr3,fr2 */
                                fr2 = fr2 - fr3;
                                /* 8c0403be  fmov fr2,fr4 */
                                /* 8c0403c0  fmov fr2,fr3 */
                                /* 8c0403c2  fmul fr4,fr3 */
                                fr3 = fr2 * fr2;
                                /* 8c0403c4  fmov.s fr2,@(r0,r15) */
                                wrf32(r0 + r15, fr2);
                                /* 8c0403c6  mov #48,r0 */
                                /* 8c0403c8  fmov.s @(r0,r15),fr5 */
                                fr5 = rdf32(r15 + 0x30u);
                                /* 8c0403ca  mov #4,r0 */
                                r0 = 0x4u;
                                /* 8c0403cc  fmov fr5,fr0 */
                                /* 8c0403ce  fmac fr0,fr5,fr3 */
                                fr3 = sh4_fmac(fr5, fr5, fr3);
                                /* 8c0403d0  fmov.s fr3,@(r0,r15) */
                                wrf32(r0 + r15, fr3);
                                /* 8c0403d2  mov #28,r0 */
                                /* 8c0403d4  fmov.s @(r0,r15),fr2 */
                                /* 8c0403d6  fcmp/gt fr3,fr2 */
                                /* 8c0403d8  bf 0x8c0403fe */
                                if (rdf32(r15 + 0x1cu) > fr3) {
                                    /* 8c0403da  mov.w @(0x8c04044a),r5 */
                                    /* 8c0403dc  mov r11,r6 */
                                    /* 8c0403de  mov.w @(0x8c040444),r0 */
                                    r0 = 0x84u;
                                    /* 8c0403e0  add #36,r6 */
                                    r6 = r11 + 36u;
                                    /* 8c0403e2  mov.l @(0x8c040460),r3 */
                                    /* 8c0403e4  add r12,r5 */
                                    r5 = 0x130u + r12;
                                    /* 8c0403e6  jsr @r3; 8c0403e8  mov.l @(r0,r12),r4 */
                                    r4 = rd32(r0 + r12);
                                    a.r[0] = r4;
                                    a.r[1] = r5;
                                    a.r[2] = r6;
                                    r0 = tc_call(0x8c047042u, &a);
                                    r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
                                    /* 8c0403ea  mov r0,r4 */
                                    r4 = r0;
                                    /* 8c0403ec  cmp/eq r13,r4 */
                                    /* 8c0403ee  bt 0x8c0403f4 */
                                    /* 8c0403f0  tst r4,r4 */
                                    /* 8c0403f2  bf 0x8c0403fe */
                                    if (r0 == r13 || r4 == 0) {
                                        /* 8c0403f4  mov #4,r0 */
                                        /* 8c0403f6  fmov.s @(r0,r15),fr3 */
                                        fr3 = rdf32(r15 + 0x4u);
                                        /* 8c0403f8  mov #28,r0 */
                                        r0 = 0x1cu;
                                        /* 8c0403fa  fmov.s fr3,@(r0,r15) */
                                        wrf32(r0 + r15, fr3);
                                        /* 8c0403fc  mov.l r13,@(24,r15) */
                                        wr32(r15 + 24u, r13);
                                    }
                                }
                            }
                        }
                    }
                }
                /* 8c0403fe  mov.w @(0x8c04044c),r0 */
                /* 8c040400  mov.l @(r0,r10),r13 */
                r13 = rd32(r10 + 0x134u);
            }
            /* 8c040406  mov.l @(24,r15),r0 */
            r0 = rd32(r15 + 24u);
        } else {
            /* 8c0402d2  bra 0x8c040408; 8c0402d4  mov #0,r0 */
            r0 = 0x0u;
        }
    }
    /* 8c040408  add #60,r15 */
    r15 += 60u;
    /* 8c04040a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04040c  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c04040e  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c040410  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c040412  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c040414  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c040416  rts; 8c040418  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
