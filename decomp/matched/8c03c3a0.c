#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c03c3a0(s32 param_5, u32 param_6)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_5;
    r5 = (u32)param_6;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c03c3a0  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c03c3a2  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c03c3a4  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c03c3a6  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c03c3a8  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c03c3aa  add #-60,r15 */
    r15 -= 60u;
    /* 8c03c3ac  mov.w @(0x8c03c478),r0 */
    /* 8c03c3ae  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c03c3b0  mov.l @(r0,r4),r5 */
    r5 = rd32(r4 + 0x10cu);
    /* 8c03c3b2  add #-4,r0 */
    /* 8c03c3b4  mov.l @(r0,r4),r13 */
    r13 = rd32(r4 + 0x108u);
    /* 8c03c3b6  add #-36,r0 */
    /* 8c03c3b8  mov.w @(0x8c03c47a),r10 */
    /* 8c03c3ba  mov r15,r4 */
    r4 = r15;
    /* 8c03c3bc  fmov.s @(r0,r5),fr3 */
    fr3 = rdf32(r5 + 0xe4u);
    /* 8c03c3be  mov r13,r12 */
    /* 8c03c3c0  mov.l @(0x8c03c47c),r3 */
    /* 8c03c3c2  add r5,r10 */
    r10 = 0xd8u + r5;
    /* 8c03c3c4  mov r13,r11 */
    r11 = r13;
    /* 8c03c3c6  mov r11,r5 */
    /* 8c03c3c8  add #84,r12 */
    r12 = r13 + 84u;
    /* 8c03c3ca  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    /* 8c03c3cc  jsr @r3; 8c03c3ce  add #24,r4 */
    r4 += 24u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r11;
    r0 = tc_call(0x8c062e1eu, &a);
    r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c03c3d0  mov.l @(4,r15),r3 */
    /* 8c03c3d2  mov #4,r2 */
    /* 8c03c3d4  cmp/hs r2,r3 */
    /* 8c03c3d6  bt 0x8c03c49c */
    do {
        if (rd32(r15 + 4u) >= 0x4u) {
            /* 8c03c49c  mov.w @(0x8c03c518),r0 */
            /* 8c03c49e  fldi0 fr3 */
            fr3 = 0.0f;
            /* 8c03c4a0  fmov.s @(r0,r13),fr2 */
            /* 8c03c4a2  fcmp/eq fr3,fr2 */
            /* 8c03c4a4  bf 0x8c03c4e0 */
            /* 8c03c4a6  mov.w @(0x8c03c51a),r0 */
            /* 8c03c4a8  fmov.s @(r0,r13),fr2 */
            /* 8c03c4aa  fcmp/eq fr3,fr2 */
            /* 8c03c4ac  bf 0x8c03c4e0 */
            if (rdf32(r13 + 0x144u) == fr3 && rdf32(r13 + 0x140u) == fr3) {
                /* 8c03c4ae  mov.l @(0x8c03c520),r1 */
                /* 8c03c4b0  mov r12,r4 */
                r4 = r12;
                /* 8c03c4b2  jsr @r1; 8c03c4b4  add #84,r4 */
                r4 += 84u;
                a.r[0] = r4;
                a.r[1] = 0;
                r0 = tc_call(0x8c0612e4u, &a);
                fr0 = u2f(r0);
                r10 = sh4_r(10); r12 = sh4_r(12);
                /* 8c03c4b6  mova @(0x8c03c524),r0 */
                /* 8c03c4b8  fmov.s @r0,fr3 */
                /* 8c03c4ba  fcmp/gt fr3,fr0 */
                /* 8c03c4bc  bt 0x8c03c4e0 */
                if (!(fr0 > rdf32(0x8c03c524u))) {
                    /* 8c03c4be  mov.l @(0x8c03c520),r2 */
                    /* 8c03c4c0  mov r12,r4 */
                    r4 = r12;
                    /* 8c03c4c2  jsr @r2; 8c03c4c4  add #108,r4 */
                    r4 += 108u;
                    a.r[0] = r4;
                    a.r[1] = 0;
                    r0 = tc_call(0x8c0612e4u, &a);
                    fr0 = u2f(r0);
                    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c03c4c6  mova @(0x8c03c524),r0 */
                    /* 8c03c4c8  fmov.s @r0,fr3 */
                    /* 8c03c4ca  fcmp/gt fr3,fr0 */
                    /* 8c03c4cc  bt 0x8c03c4e0 */
                    if (!(fr0 > rdf32(0x8c03c524u))) {
                        /* 8c03c4ce  mov.w @(0x8c03c51c),r4 */
                        r4 = 0xe8u;
                        /* 8c03c4d0  mov r11,r5 */
                        /* 8c03c4d2  mov.l @(0x8c03c528),r2 */
                        /* 8c03c4d4  add #36,r5 */
                        r5 = r11 + 36u;
                        /* 8c03c4d6  jsr @r2; 8c03c4d8  add r13,r4 */
                        r4 += r13;
                        a.r[0] = r4;
                        a.r[1] = r5;
                        r0 = tc_call(0x8c061378u, &a);
                        fr0 = u2f(r0);
                        r10 = sh4_r(10); r12 = sh4_r(12);
                        /* 8c03c4da  fldi1 fr3 */
                        /* 8c03c4dc  fcmp/gt fr3,fr0 */
                        /* 8c03c4de  bf 0x8c03c50a */
                        if (!(fr0 > (1.0f))) break;
                    }
                }
            }
            /* 8c03c4e0  mov r12,r6 */
            /* 8c03c4e2  add #72,r6 */
            r6 = r12 + 72u;
            /* 8c03c4e4  mova @(0x8c03c52c),r0 */
            /* 8c03c4e6  mov r10,r5 */
            /* 8c03c4e8  mov r6,r4 */
            /* 8c03c4ea  fmov.s @r0,fr3 */
            fr3 = rdf32(0x8c03c52cu);
            /* 8c03c4ec  fmov.s @r15,fr10 */
            fr10 = rdf32(r15);
            /* 8c03c4ee  fmov.s @r5+,fr8 */
            fr8 = rdf32(r10);
            r5 = r10 + 4u;
            /* 8c03c4f0  fmov.s @r4+,fr7 */
            fr7 = rdf32(r6);
            r4 = r6 + 4u;
            /* 8c03c4f2  fmul fr3,fr10 */
            fr10 = fr10 * fr3;
            /* 8c03c4f4  fmov.s @r5+,fr9 */
            fr9 = rdf32(r5);
            r5 += 4u;
            /* 8c03c4f6  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c03c4f8  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c03c4fa  fmov.s @r4,fr6 */
            fr6 = rdf32(r4);
            /* 8c03c4fc  fmov fr10,fr0 */
            fr0 = fr10;
            /* 8c03c4fe  fmac fr0,fr9,fr5 */
            fr5 = sh4_fmac(fr0, fr9, fr5);
            /* 8c03c500  fmac fr0,fr4,fr6 */
            fr6 = sh4_fmac(fr0, fr4, fr6);
            /* 8c03c502  fmac fr0,fr8,fr7 */
            fr7 = sh4_fmac(fr0, fr8, fr7);
            /* 8c03c504  fmov.s fr6,@r4 */
            wrf32(r4, fr6);
            /* 8c03c506  fmov.s fr5,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr5);
            /* 8c03c508  fmov.s fr7,@r6 */
            wrf32(r6, fr7);
        } else {
            /* 8c03c3d8  mov.l @(4,r15),r3 */
            /* 8c03c3da  tst r3,r3 */
            /* 8c03c3dc  bf 0x8c03c450 */
            if (rd32(r15 + 4u) != 0) {
                /* 8c03c450  fmov.s @r15,fr5 */
                fr5 = rdf32(r15);
            } else {
                /* 8c03c3de  mov.l @(0x8c03c480),r3 */
                /* 8c03c3e0  mov r15,r5 */
                /* 8c03c3e2  add #36,r5 */
                r5 = r15 + 36u;
                /* 8c03c3e4  jsr @r3; 8c03c3e6  mov r10,r4 */
                r4 = r10;
                a.r[0] = r10;
                a.r[1] = r5;
                r0 = tc_call(0x8c0612ccu, &a);
                fr0 = u2f(r0);
                r10 = sh4_r(10); r12 = sh4_r(12);
                /* 8c03c3e8  mova @(0x8c03c484),r0 */
                /* 8c03c3ea  fmov.s @r0,fr3 */
                /* 8c03c3ec  fcmp/gt fr3,fr0 */
                /* 8c03c3ee  bf 0x8c03c450 */
                if (!(fr0 > rdf32(0x8c03c484u))) {
                    /* 8c03c450  fmov.s @r15,fr5 */
                    fr5 = rdf32(r15);
                } else {
                    /* 8c03c3f0  mova @(0x8c03c488),r0 */
                    /* 8c03c3f2  mov r15,r5 */
                    /* 8c03c3f4  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c03c488u);
                    /* 8c03c3f6  mov #12,r0 */
                    r0 = 0xcu;
                    /* 8c03c3f8  mov.l @(0x8c03c480),r3 */
                    /* 8c03c3fa  mov r12,r4 */
                    r4 = r12;
                    /* 8c03c3fc  fmov.s fr3,@(r0,r15) */
                    wrf32(r0 + r15, fr3);
                    /* 8c03c3fe  mova @(0x8c03c48c),r0 */
                    /* 8c03c400  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c03c48cu);
                    /* 8c03c402  mov #8,r0 */
                    r0 = 0x8u;
                    /* 8c03c404  add #48,r5 */
                    r5 = r15 + 48u;
                    /* 8c03c406  fmov.s fr3,@(r0,r15) */
                    wrf32(r0 + r15, fr3);
                    /* 8c03c408  mova @(0x8c03c490),r0 */
                    /* 8c03c40a  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c03c490u);
                    /* 8c03c40c  mov #20,r0 */
                    r0 = 0x14u;
                    /* 8c03c40e  fmov.s fr3,@(r0,r15) */
                    wrf32(r0 + r15, fr3);
                    /* 8c03c410  mova @(0x8c03c494),r0 */
                    /* 8c03c412  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c03c494u);
                    /* 8c03c414  mov #16,r0 */
                    r0 = 0x10u;
                    /* 8c03c416  fmov.s fr3,@(r0,r15) */
                    wrf32(r0 + r15, fr3);
                    /* 8c03c418  jsr @r3; 8c03c41a  add #84,r4 */
                    r4 += 84u;
                    a.r[0] = r4;
                    a.r[1] = r5;
                    r0 = tc_call(0x8c0612ccu, &a);
                    fr0 = u2f(r0);
                    r10 = sh4_r(10); r12 = sh4_r(12);
                    /* 8c03c41c  mov #8,r0 */
                    /* 8c03c41e  fmov fr0,fr4 */
                    fr4 = fr0;
                    /* 8c03c420  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x8u);
                    /* 8c03c422  fcmp/gt fr3,fr4 */
                    /* 8c03c424  bf 0x8c03c42a */
                    if (!(fr4 > fr3)) {
                        /* 8c03c42a  mov #12,r0 */
                        /* 8c03c42c  fmov.s @(r0,r15),fr2 */
                        fr2 = rdf32(r15 + 0xcu);
                        /* 8c03c42e  fcmp/gt fr4,fr2 */
                        /* 8c03c430  bf 0x8c03c434 */
                        if (fr2 > fr4) {
                            /* 8c03c432  fmov fr2,fr4 */
                            fr4 = fr2;
                        }
                    } else {
                        /* 8c03c426  bra 0x8c03c434; 8c03c428  fmov fr3,fr4 */
                        fr4 = fr3;
                    }
                    /* 8c03c434  mov #16,r0 */
                    /* 8c03c436  fmov fr4,fr0 */
                    fr0 = fr4;
                    /* 8c03c438  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x10u);
                    /* 8c03c43a  mov #20,r0 */
                    /* 8c03c43c  fmov.s @(r0,r15),fr2 */
                    fr2 = rdf32(r15 + 0x14u);
                    /* 8c03c43e  mova @(0x8c03c498),r0 */
                    /* 8c03c440  fmov.s @r0,fr1 */
                    fr1 = rdf32(0x8c03c498u);
                    /* 8c03c442  fmac fr0,fr2,fr3 */
                    fr3 = sh4_fmac(fr0, fr2, fr3);
                    /* 8c03c444  fmov.s @r15,fr2 */
                    /* 8c03c446  fmul fr2,fr3 */
                    /* 8c03c448  fmul fr1,fr3 */
                    /* 8c03c44a  fmov fr3,fr5 */
                    fr5 = ((fr3 * rdf32(r15)) * fr1);
                    /* 8c03c44c  bra 0x8c03c452; 8c03c44e  fneg fr5 */
                    fr5 = -fr5;
                }
            }
            /* 8c03c452  mov r12,r6 */
            /* 8c03c454  add #72,r6 */
            r6 = r12 + 72u;
            /* 8c03c456  mov r10,r5 */
            /* 8c03c458  mov r6,r4 */
            /* 8c03c45a  fmov.s @r5+,fr9 */
            fr9 = rdf32(r10);
            r5 = r10 + 4u;
            /* 8c03c45c  fmov.s @r4+,fr6 */
            fr6 = rdf32(r6);
            r4 = r6 + 4u;
            /* 8c03c45e  fmov.s @r5+,fr8 */
            fr8 = rdf32(r5);
            r5 += 4u;
            /* 8c03c460  fmov.s @r4+,fr7 */
            fr7 = rdf32(r4);
            r4 += 4u;
            /* 8c03c462  fmov fr5,fr10 */
            fr10 = fr5;
            /* 8c03c464  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c03c466  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c03c468  fmov fr10,fr0 */
            fr0 = fr10;
            /* 8c03c46a  fmac fr0,fr8,fr7 */
            fr7 = sh4_fmac(fr0, fr8, fr7);
            /* 8c03c46c  fmac fr0,fr4,fr5 */
            fr5 = sh4_fmac(fr0, fr4, fr5);
            /* 8c03c46e  fmac fr0,fr9,fr6 */
            fr6 = sh4_fmac(fr0, fr9, fr6);
            /* 8c03c470  fmov.s fr5,@r4 */
            wrf32(r4, fr5);
            /* 8c03c472  fmov.s fr7,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr7);
            /* 8c03c474  bra 0x8c03c50a; 8c03c476  fmov.s fr6,@r6 */
            wrf32(r6, fr6);
        }
    } while (0);
    /* 8c03c50a  add #60,r15 */
    r15 += 60u;
    /* 8c03c50c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c03c50e  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c03c510  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c03c512  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c03c514  rts; 8c03c516  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
