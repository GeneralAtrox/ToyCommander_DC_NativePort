#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }

void fn_8c09256c(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_s0, u32 param_s1, u32 param_s2, u32 param_s3, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_s0;
    (void)param_s1;
    (void)param_s2;
    (void)param_s3;
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r7 = (u32)param_r7;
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
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c09256c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c09256e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c092570  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c092572  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c092574  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c092576  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c092578  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c09257a  mov.w @(0x8c0926d0),r0 */
    /* 8c09257c  add r0,r15 */
    r15 += 0xffffff50u;
    /* 8c09257e  mov.w @(0x8c0926d2),r0 */
    /* 8c092580  mov r4,r8 */
    r8 = r4;
    /* 8c092582  mov r5,r9 */
    r9 = r5;
    /* 8c092584  mov.l r7,@(24,r15) */
    wr32(r15 + 24u, r7);
    /* 8c092586  mov.l @(r0,r15),r13 */
    r13 = rd32(r15 + 0xccu);
    /* 8c092588  mov r6,r10 */
    r10 = r6;
    /* 8c09258a  mov.w @(0x8c0926d4),r0 */
    /* 8c09258c  mov.w @(0x8c0926d8),r7 */
    /* 8c09258e  mov.l @(r0,r15),r12 */
    r12 = rd32(r15 + 0xd4u);
    /* 8c092590  mov.w @(0x8c0926d6),r0 */
    /* 8c092592  add r15,r7 */
    r7 = 0xa4u + r15;
    /* 8c092594  mov r12,r5 */
    /* 8c092596  mov r7,r6 */
    /* 8c092598  mov.l @(r0,r15),r3 */
    r3 = rd32(r15 + 0xd8u);
    /* 8c09259a  mov #28,r0 */
    r0 = 0x1cu;
    /* 8c09259c  add #8,r6 */
    r6 = r7 + 8u;
    /* 8c09259e  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c0925a0  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c0925a2  mov #56,r0 */
    r0 = 0x38u;
    /* 8c0925a4  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c0925a6  mov.l @r15,r4 */
    r4 = rd32(r15);
    /* 8c0925a8  fmov.s @r5+,fr6 */
    fr6 = rdf32(r12);
    r5 = r12 + 4u;
    /* 8c0925aa  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c0925ac  fmov.s @r5+,fr7 */
    fr7 = rdf32(r5);
    r5 += 4u;
    /* 8c0925ae  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c0925b0  fsub fr6,fr9 */
    fr9 = fr9 - fr6;
    /* 8c0925b2  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c0925b4  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c0925b6  fsub fr7,fr8 */
    fr8 = fr8 - fr7;
    /* 8c0925b8  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c0925ba  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c0925bc  fmov.s fr8,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr8);
    /* 8c0925be  mov.w @(0x8c0926da),r0 */
    /* 8c0925c0  mov r13,r5 */
    /* 8c0925c2  fmov.s fr9,@r7 */
    wrf32(r7, fr9);
    /* 8c0925c4  mov.l @(r0,r15),r4 */
    r4 = rd32(r15 + 0xd0u);
    /* 8c0925c6  fmov.s @r5+,fr7 */
    fr7 = rdf32(r13);
    r5 = r13 + 4u;
    /* 8c0925c8  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c0925ca  fmov.s @r5+,fr6 */
    fr6 = rdf32(r5);
    r5 += 4u;
    /* 8c0925cc  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c0925ce  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c0925d0  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c0925d2  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c0925d4  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c0925d6  mov.w @(0x8c0926dc),r7 */
    /* 8c0925d8  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c0925da  mov.w @(0x8c0926dc),r5 */
    /* 8c0925dc  add r15,r7 */
    r7 = 0x98u + r15;
    /* 8c0925de  mov.l @(0x8c0926e0),r11 */
    r11 = 0x8c0612ccu;
    /* 8c0925e0  mov r7,r6 */
    /* 8c0925e2  add #8,r6 */
    r6 = r7 + 8u;
    /* 8c0925e4  mov.w @(0x8c0926d8),r4 */
    r4 = 0xa4u;
    /* 8c0925e6  add r15,r5 */
    r5 = 0x98u + r15;
    /* 8c0925e8  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c0925ea  fmov.s fr8,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr8);
    /* 8c0925ec  fmov.s fr9,@r7 */
    wrf32(r7, fr9);
    /* 8c0925ee  jsr @r11; 8c0925f0  add r15,r4 */
    r4 += r15;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c0925f2  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c0925f4  fcmp/gt fr0,fr3 */
    t = fr3 > fr0;
    /* 8c0925f6  mov #32,r0 */
    r0 = 0x20u;
    /* 8c0925f8  bf/s 0x8c0926e8; 8c0925fa  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    do {
        if (!t) {
            /* 8c0926e8  mov #32,r0 */
            /* 8c0926ea  fmov.s @(r0,r15),fr2 */
            /* 8c0926ec  fcmp/gt fr3,fr2 */
            /* 8c0926ee  bf 0x8c0927c8 */
            if (rdf32(r15 + 0x20u) > fr3) {
                /* 8c0926f0  mov.l @r15,r4 */
                r4 = rd32(r15);
                /* 8c0926f2  mov r13,r5 */
                /* 8c0926f4  fmov.s @r5+,fr7 */
                fr7 = rdf32(r13);
                r5 = r13 + 4u;
                /* 8c0926f6  fmov.s @r4+,fr9 */
                fr9 = rdf32(r4);
                r4 += 4u;
                /* 8c0926f8  fmov.s @r5+,fr6 */
                fr6 = rdf32(r5);
                r5 += 4u;
                /* 8c0926fa  fmov.s @r4+,fr8 */
                fr8 = rdf32(r4);
                r4 += 4u;
                /* 8c0926fc  fsub fr7,fr9 */
                fr9 = fr9 - fr7;
                /* 8c0926fe  fmov.s @r5,fr4 */
                fr4 = rdf32(r5);
                /* 8c092700  fmov.s @r4,fr5 */
                fr5 = rdf32(r4);
                /* 8c092702  fsub fr6,fr8 */
                fr8 = fr8 - fr6;
                /* 8c092704  mov.w @(0x8c0927bc),r7 */
                /* 8c092706  fsub fr4,fr5 */
                fr5 = fr5 - fr4;
                /* 8c092708  mov.w @(0x8c0927be),r5 */
                /* 8c09270a  add r15,r7 */
                r7 = 0x8cu + r15;
                /* 8c09270c  mov.w @(0x8c0927bc),r4 */
                r4 = 0x8cu;
                /* 8c09270e  mov r7,r6 */
                /* 8c092710  add #8,r6 */
                r6 = r7 + 8u;
                /* 8c092712  add r15,r5 */
                r5 = 0xa4u + r15;
                /* 8c092714  fmov.s fr5,@r6 */
                wrf32(r6, fr5);
                /* 8c092716  fmov.s fr8,@-r6 */
                r6 -= 4u;
                wrf32(r6, fr8);
                /* 8c092718  fmov.s fr9,@r7 */
                wrf32(r7, fr9);
                /* 8c09271a  jsr @r11; 8c09271c  add r15,r4 */
                r4 += r15;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                r0 = tc_call(r11, &a);
                fr0 = u2f(r0);
                r13 = sh4_r(13);
                /* 8c09271e  mov #32,r0 */
                /* 8c092720  fldi0 fr2 */
                fr2 = 0.0f;
                /* 8c092722  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x20u);
                /* 8c092724  mov #20,r0 */
                r0 = 0x14u;
                /* 8c092726  fdiv fr3,fr0 */
                fr0 = fr0 / fr3;
                /* 8c092728  fcmp/gt fr0,fr2 */
                t = fr2 > fr0;
                /* 8c09272a  bt/s 0x8c0927c8; 8c09272c  fmov.s fr0,@(r0,r15) */
                wrf32(r0 + r15, fr0);
                if (!t) {
                    /* 8c09272e  mov.w @(0x8c0927c0),r5 */
                    /* 8c092730  mov r13,r4 */
                    /* 8c092732  fmov.s @r4+,fr9 */
                    fr9 = rdf32(r13);
                    r4 = r13 + 4u;
                    /* 8c092734  mov #20,r0 */
                    /* 8c092736  add r15,r5 */
                    r5 = 0x98u + r15;
                    /* 8c092738  fmov.s @(r0,r15),fr0 */
                    fr0 = rdf32(r15 + 0x14u);
                    /* 8c09273a  fmov.s @r5+,fr6 */
                    fr6 = rdf32(r5);
                    r5 += 4u;
                    /* 8c09273c  mov r15,r7 */
                    /* 8c09273e  fmov.s @r4+,fr8 */
                    fr8 = rdf32(r4);
                    r4 += 4u;
                    /* 8c092740  add #92,r7 */
                    r7 = r15 + 92u;
                    /* 8c092742  fmov.s @r5+,fr7 */
                    fr7 = rdf32(r5);
                    r5 += 4u;
                    /* 8c092744  fmac fr0,fr6,fr9 */
                    fr9 = sh4_fmac(fr0, fr6, fr9);
                    /* 8c092746  fmov.s @r4,fr5 */
                    fr5 = rdf32(r4);
                    /* 8c092748  mov r7,r6 */
                    /* 8c09274a  fmov.s @r5,fr4 */
                    fr4 = rdf32(r5);
                    /* 8c09274c  fmac fr0,fr7,fr8 */
                    fr8 = sh4_fmac(fr0, fr7, fr8);
                    /* 8c09274e  add #8,r6 */
                    r6 = r7 + 8u;
                    /* 8c092750  mov.l @(0x8c0927c4),r3 */
                    /* 8c092752  fmac fr0,fr4,fr5 */
                    fr5 = sh4_fmac(fr0, fr4, fr5);
                    /* 8c092754  mov r15,r4 */
                    r4 = r15;
                    /* 8c092756  fmov.s fr5,@r6 */
                    wrf32(r6, fr5);
                    /* 8c092758  fmov.s fr8,@-r6 */
                    r6 -= 4u;
                    wrf32(r6, fr8);
                    /* 8c09275a  fmov.s fr9,@r7 */
                    wrf32(r7, fr9);
                    /* 8c09275c  mov.l @r15,r5 */
                    r5 = rd32(r15);
                    /* 8c09275e  jsr @r3; 8c092760  add #92,r4 */
                    r4 += 92u;
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    r0 = tc_call(0x8c061378u, &a);
                    fr0 = u2f(r0);
                    r10 = sh4_r(10); r11 = sh4_r(11);
                    /* 8c092762  mov #56,r0 */
                    /* 8c092764  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x38u);
                    /* 8c092766  fmov fr3,fr2 */
                    /* 8c092768  fmul fr3,fr2 */
                    fr2 = fr3 * fr3;
                    /* 8c09276a  fcmp/gt fr0,fr2 */
                    /* 8c09276c  bf 0x8c0927c8 */
                    if (fr2 > fr0) {
                        /* 8c09276e  mov r15,r4 */
                        /* 8c092770  add #92,r4 */
                        r4 = r15 + 92u;
                        /* 8c092772  mov r10,r6 */
                        /* 8c092774  fmov.s @r4+,fr9 */
                        fr9 = rdf32(r4);
                        r4 += 4u;
                        /* 8c092776  fmov.s @r6+,fr7 */
                        fr7 = rdf32(r10);
                        r6 = r10 + 4u;
                        /* 8c092778  fmov.s @r4+,fr8 */
                        fr8 = rdf32(r4);
                        r4 += 4u;
                        /* 8c09277a  fmov.s @r6+,fr6 */
                        fr6 = rdf32(r6);
                        r6 += 4u;
                        /* 8c09277c  fsub fr7,fr9 */
                        fr9 = fr9 - fr7;
                        /* 8c09277e  fmov.s @r4,fr5 */
                        fr5 = rdf32(r4);
                        /* 8c092780  fmov.s @r6,fr4 */
                        fr4 = rdf32(r6);
                        /* 8c092782  fsub fr6,fr8 */
                        fr8 = fr8 - fr6;
                        /* 8c092784  mov.w @(0x8c0927bc),r7 */
                        /* 8c092786  fsub fr4,fr5 */
                        fr5 = fr5 - fr4;
                        /* 8c092788  mov.w @(0x8c0927bc),r4 */
                        r4 = 0x8cu;
                        /* 8c09278a  add r15,r7 */
                        r7 = 0x8cu + r15;
                        /* 8c09278c  mov r7,r5 */
                        /* 8c09278e  add #8,r5 */
                        r5 = r7 + 8u;
                        /* 8c092790  fmov.s fr5,@r5 */
                        wrf32(r5, fr5);
                        /* 8c092792  fmov.s fr8,@-r5 */
                        r5 -= 4u;
                        wrf32(r5, fr8);
                        /* 8c092794  fmov.s fr9,@r7 */
                        wrf32(r7, fr9);
                        /* 8c092796  mov.l @(24,r15),r5 */
                        r5 = rd32(r15 + 24u);
                        /* 8c092798  jsr @r11; 8c09279a  add r15,r4 */
                        r4 += r15;
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = 0;
                        a.r[3] = r7;
                        r0 = tc_call(r11, &a);
                        fr0 = u2f(r0);
                        r8 = sh4_r(8); r9 = sh4_r(9);
                        /* 8c09279c  fmov.s @r9,fr3 */
                        fr3 = rdf32(r9);
                        /* 8c09279e  fmov fr0,fr4 */
                        fr4 = fr0;
                        /* 8c0927a0  fcmp/gt fr4,fr3 */
                        /* 8c0927a2  bt 0x8c0927a8 */
                        if (fr3 > fr4) {
                            /* 8c0927a8  mov r15,r2 */
                            /* 8c0927aa  add #92,r2 */
                            r2 = r15 + 92u;
                            /* 8c0927ac  fmov.s fr4,@r9 */
                            wrf32(r9, fr4);
                            /* 8c0927ae  mov.l @r2,r3 */
                            r3 = rd32(r2);
                            /* 8c0927b0  mov.l @(4,r2),r1 */
                            r1 = rd32(r2 + 4u);
                            /* 8c0927b2  mov.l r3,@r8 */
                            wr32(r8, r3);
                            /* 8c0927b4  mov.l r1,@(4,r8) */
                            wr32(r8 + 4u, r1);
                            /* 8c0927b6  mov.l @(8,r2),r3 */
                            r3 = rd32(r2 + 8u);
                            /* 8c0927b8  bra 0x8c092aec; 8c0927ba  mov.l r3,@(8,r8) */
                            wr32(r8 + 8u, r3);
                            break;
                        }
                        /* 8c0927a4  bra 0x8c092aec; 8c0927a6  nop */
                        break;
                    }
                }
            }
        } else {
            /* 8c0925fc  mov r12,r4 */
            /* 8c0925fe  mov r13,r5 */
            /* 8c092600  fmov.s @r4+,fr8 */
            fr8 = rdf32(r12);
            r4 = r12 + 4u;
            /* 8c092602  fmov.s @r5+,fr7 */
            fr7 = rdf32(r13);
            r5 = r13 + 4u;
            /* 8c092604  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c092606  fmov.s @r5+,fr6 */
            fr6 = rdf32(r5);
            r5 += 4u;
            /* 8c092608  fsub fr7,fr8 */
            fr8 = fr8 - fr7;
            /* 8c09260a  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c09260c  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c09260e  fsub fr6,fr9 */
            fr9 = fr9 - fr6;
            /* 8c092610  mov.w @(0x8c0926de),r7 */
            /* 8c092612  fsub fr4,fr5 */
            fr5 = fr5 - fr4;
            /* 8c092614  mov.w @(0x8c0926d8),r5 */
            /* 8c092616  add r15,r7 */
            r7 = 0x8cu + r15;
            /* 8c092618  mov.w @(0x8c0926de),r4 */
            r4 = 0x8cu;
            /* 8c09261a  mov r7,r6 */
            /* 8c09261c  add #8,r6 */
            r6 = r7 + 8u;
            /* 8c09261e  add r15,r5 */
            r5 = 0xa4u + r15;
            /* 8c092620  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
            /* 8c092622  fmov.s fr9,@-r6 */
            r6 -= 4u;
            wrf32(r6, fr9);
            /* 8c092624  fmov.s fr8,@r7 */
            wrf32(r7, fr8);
            /* 8c092626  jsr @r11; 8c092628  add r15,r4 */
            r4 += r15;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            r0 = tc_call(r11, &a);
            fr0 = u2f(r0);
            r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c09262a  mov #32,r0 */
            /* 8c09262c  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c09262e  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x20u);
            /* 8c092630  mov #12,r0 */
            r0 = 0xcu;
            /* 8c092632  fdiv fr3,fr0 */
            fr0 = fr0 / fr3;
            /* 8c092634  fcmp/gt fr0,fr2 */
            t = fr2 > fr0;
            /* 8c092636  bf/s 0x8c09263e; 8c092638  fmov.s fr0,@(r0,r15) */
            wrf32(r0 + r15, fr0);
            if (!t) {
                /* 8c09263e  mov.w @(0x8c0926dc),r5 */
                /* 8c092640  mov r13,r4 */
                /* 8c092642  fmov.s @r4+,fr8 */
                fr8 = rdf32(r13);
                r4 = r13 + 4u;
                /* 8c092644  mov #12,r0 */
                /* 8c092646  add r15,r5 */
                r5 = 0x98u + r15;
                /* 8c092648  fmov.s @(r0,r15),fr0 */
                fr0 = rdf32(r15 + 0xcu);
                /* 8c09264a  fmov.s @r5+,fr6 */
                fr6 = rdf32(r5);
                r5 += 4u;
                /* 8c09264c  mov r15,r7 */
                /* 8c09264e  fmov.s @r4+,fr9 */
                fr9 = rdf32(r4);
                r4 += 4u;
                /* 8c092650  add #92,r7 */
                r7 = r15 + 92u;
                /* 8c092652  fmov.s @r5+,fr7 */
                fr7 = rdf32(r5);
                r5 += 4u;
                /* 8c092654  fmac fr0,fr6,fr8 */
                fr8 = sh4_fmac(fr0, fr6, fr8);
                /* 8c092656  fmov.s @r4,fr5 */
                fr5 = rdf32(r4);
                /* 8c092658  mov r7,r6 */
                /* 8c09265a  fmov.s @r5,fr4 */
                fr4 = rdf32(r5);
                /* 8c09265c  fmac fr0,fr7,fr9 */
                fr9 = sh4_fmac(fr0, fr7, fr9);
                /* 8c09265e  add #8,r6 */
                r6 = r7 + 8u;
                /* 8c092660  mov.l @(0x8c0926e4),r2 */
                /* 8c092662  fmac fr0,fr4,fr5 */
                fr5 = sh4_fmac(fr0, fr4, fr5);
                /* 8c092664  mov r15,r4 */
                r4 = r15;
                /* 8c092666  mov r12,r5 */
                r5 = r12;
                /* 8c092668  fmov.s fr5,@r6 */
                wrf32(r6, fr5);
                /* 8c09266a  fmov.s fr9,@-r6 */
                r6 -= 4u;
                wrf32(r6, fr9);
                /* 8c09266c  fmov.s fr8,@r7 */
                wrf32(r7, fr8);
                /* 8c09266e  jsr @r2; 8c092670  add #92,r4 */
                r4 += 92u;
                a.r[0] = r4;
                a.r[1] = r12;
                a.r[2] = 0;
                a.r[3] = 0;
                r0 = tc_call(0x8c061378u, &a);
                fr0 = u2f(r0);
                r10 = sh4_r(10); r11 = sh4_r(11);
                /* 8c092672  mov #28,r0 */
                /* 8c092674  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x1cu);
                /* 8c092676  fmov fr3,fr2 */
                /* 8c092678  fmul fr3,fr2 */
                fr2 = fr3 * fr3;
                /* 8c09267a  fcmp/gt fr0,fr2 */
                /* 8c09267c  bt 0x8c092682 */
                if (fr2 > fr0) {
                    /* 8c092682  mov r15,r4 */
                    /* 8c092684  add #92,r4 */
                    r4 = r15 + 92u;
                    /* 8c092686  mov r10,r6 */
                    /* 8c092688  fmov.s @r4+,fr8 */
                    fr8 = rdf32(r4);
                    r4 += 4u;
                    /* 8c09268a  fmov.s @r6+,fr6 */
                    fr6 = rdf32(r10);
                    r6 = r10 + 4u;
                    /* 8c09268c  fmov.s @r4+,fr9 */
                    fr9 = rdf32(r4);
                    r4 += 4u;
                    /* 8c09268e  fmov.s @r6+,fr7 */
                    fr7 = rdf32(r6);
                    r6 += 4u;
                    /* 8c092690  fsub fr6,fr8 */
                    fr8 = fr8 - fr6;
                    /* 8c092692  fmov.s @r4,fr5 */
                    fr5 = rdf32(r4);
                    /* 8c092694  fmov.s @r6,fr4 */
                    fr4 = rdf32(r6);
                    /* 8c092696  fsub fr7,fr9 */
                    fr9 = fr9 - fr7;
                    /* 8c092698  mov.w @(0x8c0926de),r7 */
                    /* 8c09269a  fsub fr4,fr5 */
                    fr5 = fr5 - fr4;
                    /* 8c09269c  mov.w @(0x8c0926de),r4 */
                    r4 = 0x8cu;
                    /* 8c09269e  add r15,r7 */
                    r7 = 0x8cu + r15;
                    /* 8c0926a0  mov r7,r5 */
                    /* 8c0926a2  add #8,r5 */
                    r5 = r7 + 8u;
                    /* 8c0926a4  fmov.s fr5,@r5 */
                    wrf32(r5, fr5);
                    /* 8c0926a6  fmov.s fr9,@-r5 */
                    r5 -= 4u;
                    wrf32(r5, fr9);
                    /* 8c0926a8  fmov.s fr8,@r7 */
                    wrf32(r7, fr8);
                    /* 8c0926aa  mov.l @(24,r15),r5 */
                    r5 = rd32(r15 + 24u);
                    /* 8c0926ac  jsr @r11; 8c0926ae  add r15,r4 */
                    r4 += r15;
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = 0;
                    a.r[3] = r7;
                    r0 = tc_call(r11, &a);
                    fr0 = u2f(r0);
                    r8 = sh4_r(8); r9 = sh4_r(9);
                    /* 8c0926b0  fmov.s @r9,fr3 */
                    fr3 = rdf32(r9);
                    /* 8c0926b2  fmov fr0,fr4 */
                    fr4 = fr0;
                    /* 8c0926b4  fcmp/gt fr4,fr3 */
                    /* 8c0926b6  bt 0x8c0926bc */
                    if (fr3 > fr4) {
                        /* 8c0926bc  mov r15,r2 */
                        /* 8c0926be  add #92,r2 */
                        r2 = r15 + 92u;
                        /* 8c0926c0  fmov.s fr4,@r9 */
                        wrf32(r9, fr4);
                        /* 8c0926c2  mov.l @r2,r3 */
                        r3 = rd32(r2);
                        /* 8c0926c4  mov.l @(4,r2),r1 */
                        r1 = rd32(r2 + 4u);
                        /* 8c0926c6  mov.l r3,@r8 */
                        wr32(r8, r3);
                        /* 8c0926c8  mov.l r1,@(4,r8) */
                        wr32(r8 + 4u, r1);
                        /* 8c0926ca  mov.l @(8,r2),r3 */
                        r3 = rd32(r2 + 8u);
                        /* 8c0926cc  bra 0x8c092aec; 8c0926ce  mov.l r3,@(8,r8) */
                        wr32(r8 + 8u, r3);
                        break;
                    }
                    /* 8c0926b8  bra 0x8c092aec; 8c0926ba  nop */
                    break;
                }
                /* 8c09267e  bra 0x8c0927c8; 8c092680  nop */
            } else {
                /* 8c09263a  bra 0x8c0927c8; 8c09263c  nop */
            }
        }
        /* 8c0927c8  mov.l @(0x8c092978),r3 */
        /* 8c0927ca  mov.w @(0x8c09296e),r4 */
        r4 = 0xa4u;
        /* 8c0927cc  jsr @r3; 8c0927ce  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(0x8c0612e4u, &a);
        fr0 = u2f(r0);
        /* 8c0927d0  mov.w @(0x8c09296e),r5 */
        /* 8c0927d2  mov #60,r0 */
        r0 = 0x3cu;
        /* 8c0927d4  mov.l @(0x8c09297c),r3 */
        /* 8c0927d6  mov r15,r4 */
        r4 = r15;
        /* 8c0927d8  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c0927da  add r15,r5 */
        r5 = 0xa4u + r15;
        /* 8c0927dc  jsr @r3; 8c0927de  add #104,r4 */
        r4 += 104u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(0x8c062310u, &a);
        r11 = sh4_r(11);
        /* 8c0927e0  mov #28,r0 */
        /* 8c0927e2  mov r15,r5 */
        /* 8c0927e4  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x1cu);
        /* 8c0927e6  mov #56,r0 */
        /* 8c0927e8  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x38u);
        /* 8c0927ea  mov #60,r0 */
        /* 8c0927ec  fmov.s @(r0,r15),fr1 */
        fr1 = rdf32(r15 + 0x3cu);
        /* 8c0927ee  mov #64,r0 */
        r0 = 0x40u;
        /* 8c0927f0  fsub fr3,fr2 */
        fr2 = fr2 - fr3;
        /* 8c0927f2  mov.w @(0x8c092970),r4 */
        r4 = 0x98u;
        /* 8c0927f4  fsrra fr1 */
        fr1 = sh4_fsrra(fr1);
        /* 8c0927f6  add #104,r5 */
        r5 = r15 + 104u;
        /* 8c0927f8  fmul fr1,fr2 */
        fr2 = fr2 * fr1;
        /* 8c0927fa  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c0927fc  jsr @r11; 8c0927fe  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r11 = sh4_r(11);
        /* 8c092800  mov r15,r5 */
        /* 8c092802  mov.w @(0x8c092970),r4 */
        r4 = 0x98u;
        /* 8c092804  mov #44,r0 */
        r0 = 0x2cu;
        /* 8c092806  add #116,r5 */
        r5 = r15 + 116u;
        /* 8c092808  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c09280a  jsr @r11; 8c09280c  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r11 = sh4_r(11);
        /* 8c09280e  mov.w @(0x8c092972),r5 */
        /* 8c092810  mov #40,r0 */
        r0 = 0x28u;
        /* 8c092812  mov.w @(0x8c092970),r4 */
        r4 = 0x98u;
        /* 8c092814  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c092816  add r15,r5 */
        r5 = 0x80u + r15;
        /* 8c092818  jsr @r11; 8c09281a  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c09281c  mov r12,r5 */
        /* 8c09281e  mov r13,r4 */
        /* 8c092820  mov.w @(0x8c092974),r7 */
        /* 8c092822  mov #76,r0 */
        r0 = 0x4cu;
        /* 8c092824  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c092826  fmov.s @r5+,fr7 */
        fr7 = rdf32(r12);
        r5 = r12 + 4u;
        /* 8c092828  add r15,r7 */
        r7 = 0x8cu + r15;
        /* 8c09282a  fmov.s @r4+,fr8 */
        fr8 = rdf32(r13);
        r4 = r13 + 4u;
        /* 8c09282c  mov r7,r6 */
        /* 8c09282e  fmov.s @r5+,fr6 */
        fr6 = rdf32(r5);
        r5 += 4u;
        /* 8c092830  add #8,r6 */
        r6 = r7 + 8u;
        /* 8c092832  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c092834  fsub fr7,fr8 */
        fr8 = fr8 - fr7;
        /* 8c092836  fmov.s @r5,fr4 */
        fr4 = rdf32(r5);
        /* 8c092838  mov r15,r5 */
        /* 8c09283a  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c09283c  fsub fr6,fr9 */
        fr9 = fr9 - fr6;
        /* 8c09283e  mov.w @(0x8c092974),r4 */
        r4 = 0x8cu;
        /* 8c092840  add #104,r5 */
        r5 = r15 + 104u;
        /* 8c092842  fsub fr4,fr5 */
        fr5 = fr5 - fr4;
        /* 8c092844  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
        /* 8c092846  fmov.s fr9,@-r6 */
        r6 -= 4u;
        wrf32(r6, fr9);
        /* 8c092848  fmov.s fr8,@r7 */
        wrf32(r7, fr8);
        /* 8c09284a  jsr @r11; 8c09284c  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = r7;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r11 = sh4_r(11);
        /* 8c09284e  mov r15,r5 */
        /* 8c092850  mov.w @(0x8c092974),r4 */
        r4 = 0x8cu;
        /* 8c092852  mov #52,r0 */
        r0 = 0x34u;
        /* 8c092854  add #116,r5 */
        r5 = r15 + 116u;
        /* 8c092856  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c092858  jsr @r11; 8c09285a  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = r7;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r11 = sh4_r(11);
        /* 8c09285c  mov.w @(0x8c092972),r5 */
        /* 8c09285e  mov #48,r0 */
        r0 = 0x30u;
        /* 8c092860  mov.w @(0x8c092974),r4 */
        r4 = 0x8cu;
        /* 8c092862  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c092864  add r15,r5 */
        r5 = 0x80u + r15;
        /* 8c092866  jsr @r11; 8c092868  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = r7;
        r0 = tc_call(r11, &a);
        fr0 = u2f(r0);
        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c09286a  mov #44,r0 */
        /* 8c09286c  fmov fr0,fr6 */
        fr6 = fr0;
        /* 8c09286e  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x2cu);
        /* 8c092870  mov #40,r0 */
        /* 8c092872  fmov fr3,fr7 */
        /* 8c092874  fmul fr3,fr7 */
        fr7 = fr3 * fr3;
        /* 8c092876  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x28u);
        /* 8c092878  mov #76,r0 */
        /* 8c09287a  fmov fr3,fr5 */
        /* 8c09287c  fmul fr3,fr5 */
        fr5 = fr3 * fr3;
        /* 8c09287e  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x4cu);
        /* 8c092880  mov #64,r0 */
        /* 8c092882  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0x40u);
        /* 8c092884  mov #8,r0 */
        r0 = 0x8u;
        /* 8c092886  fmul fr3,fr4 */
        fr4 = fr4 * fr3;
        /* 8c092888  fadd fr5,fr7 */
        /* 8c09288a  fmov fr4,fr8 */
        /* 8c09288c  fmul fr4,fr8 */
        /* 8c09288e  fsub fr8,fr7 */
        fr7 = (fr7 + fr5) - (fr4 * fr4);
        /* 8c092890  fmov.s fr7,@(r0,r15) */
        wrf32(r0 + r15, fr7);
        /* 8c092892  mov #52,r0 */
        /* 8c092894  fmov.s @(r0,r15),fr0 */
        /* 8c092896  mov #44,r0 */
        /* 8c092898  fmov.s @(r0,r15),fr3 */
        /* 8c09289a  mov #32,r0 */
        /* 8c09289c  fmul fr0,fr3 */
        fr3 = rdf32(r15 + 0x2cu) * rdf32(r15 + 0x34u);
        /* 8c09289e  fmov fr6,fr0 */
        fr0 = fr6;
        /* 8c0928a0  fmov.s fr3,@-r15 */
        r15 -= 4u;
        wrf32(r15, fr3);
        /* 8c0928a2  fmov.s @(r0,r15),fr3 */
        /* 8c0928a4  mov #68,r0 */
        /* 8c0928a6  fmov.s @(r0,r15),fr2 */
        /* 8c0928a8  fmac fr0,fr2,fr3 */
        fr3 = sh4_fmac(fr0, rdf32(r15 + 0x44u), rdf32(r15 + 0x20u));
        /* 8c0928aa  mov #72,r0 */
        r0 = 0x48u;
        /* 8c0928ac  fmov fr3,fr1 */
        fr1 = fr3;
        /* 8c0928ae  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c0928b0  mov #68,r0 */
        /* 8c0928b2  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x44u);
        /* 8c0928b4  mov #80,r0 */
        /* 8c0928b6  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x50u);
        /* 8c0928b8  mov #48,r0 */
        /* 8c0928ba  fmul fr2,fr1 */
        fr1 = fr1 * fr2;
        /* 8c0928bc  fmov.s @r15+,fr3 */
        fr3 = rdf32(r15);
        r15 += 4u;
        /* 8c0928be  fmul fr0,fr1 */
        fr1 = fr1 * fr0;
        /* 8c0928c0  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x30u);
        /* 8c0928c2  mov #40,r0 */
        /* 8c0928c4  fsub fr1,fr3 */
        fr3 = fr3 - fr1;
        /* 8c0928c6  fmov.s @(r0,r15),fr1 */
        fr1 = rdf32(r15 + 0x28u);
        /* 8c0928c8  mov #36,r0 */
        r0 = 0x24u;
        /* 8c0928ca  fmac fr0,fr1,fr3 */
        fr3 = sh4_fmac(fr0, fr1, fr3);
        /* 8c0928cc  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c0928ce  mov #52,r0 */
        /* 8c0928d0  fmov.s @(r0,r15),fr1 */
        fr1 = rdf32(r15 + 0x34u);
        /* 8c0928d2  mov #48,r0 */
        /* 8c0928d4  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x30u);
        /* 8c0928d6  mov #68,r0 */
        /* 8c0928d8  fmov fr1,fr5 */
        /* 8c0928da  fmul fr1,fr5 */
        fr5 = fr1 * fr1;
        /* 8c0928dc  fmov fr3,fr6 */
        /* 8c0928de  fmul fr3,fr6 */
        fr6 = fr3 * fr3;
        /* 8c0928e0  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x44u);
        /* 8c0928e2  fmov fr3,fr4 */
        /* 8c0928e4  fmul fr3,fr4 */
        /* 8c0928e6  fadd fr6,fr5 */
        /* 8c0928e8  fmov fr4,fr3 */
        /* 8c0928ea  fmov fr5,fr4 */
        /* 8c0928ec  mov #36,r0 */
        /* 8c0928ee  fsub fr3,fr4 */
        fr4 = (fr5 + fr6) - (fr3 * fr3);
        /* 8c0928f0  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x24u);
        /* 8c0928f2  mov #8,r0 */
        /* 8c0928f4  fmov.s @(r0,r15),fr1 */
        fr1 = rdf32(r15 + 0x8u);
        /* 8c0928f6  mova @(0x8c092980),r0 */
        /* 8c0928f8  fmov fr3,fr2 */
        /* 8c0928fa  fmul fr3,fr2 */
        fr2 = fr3 * fr3;
        /* 8c0928fc  fmul fr4,fr1 */
        fr1 = fr1 * fr4;
        /* 8c0928fe  fmov.s @r0,fr5 */
        fr5 = rdf32(0x8c092980u);
        /* 8c092900  fmov fr2,fr4 */
        /* 8c092902  fsub fr1,fr4 */
        fr4 = fr2 - fr1;
        /* 8c092904  fmov fr4,fr2 */
        /* 8c092906  fabs fr2 */
        /* 8c092908  fcmp/gt fr2,fr5 */
        t = fr5 > f_abs(fr4);
        /* 8c09290a  bf/s 0x8c092910; 8c09290c  fldi0 fr3 */
        fr3 = 0.0f;
        if (t) {
            /* 8c09290e  fldi0 fr4 */
            fr4 = 0.0f;
        }
        /* 8c092910  fcmp/gt fr3,fr4 */
        /* 8c092912  bt 0x8c092918 */
        if (fr4 > fr3) {
            /* 8c092918  mov #8,r0 */
            /* 8c09291a  fmov.s @(r0,r15),fr3 */
            /* 8c09291c  fabs fr3 */
            fr3 = f_abs(rdf32(r15 + 0x8u));
            /* 8c09291e  fcmp/gt fr3,fr5 */
            /* 8c092920  bf 0x8c092926 */
            if (!(fr5 > fr3)) {
                /* 8c092926  mov #8,r0 */
                /* 8c092928  fldi1 fr2 */
                fr2 = 1.0f;
                /* 8c09292a  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x8u);
                /* 8c09292c  fsqrt fr4 */
                fr4 = sh4_fsqrt_rm(fr4);
                /* 8c09292e  mov #8,r0 */
                r0 = 0x8u;
                /* 8c092930  fdiv fr3,fr2 */
                fr2 = fr2 / fr3;
                /* 8c092932  fmov fr4,fr1 */
                fr1 = fr4;
                /* 8c092934  fmov.s fr2,@(r0,r15) */
                wrf32(r0 + r15, fr2);
                /* 8c092936  mov #72,r0 */
                r0 = 0x48u;
                /* 8c092938  fmov.s fr4,@(r0,r15) */
                wrf32(r0 + r15, fr4);
                /* 8c09293a  mov #36,r0 */
                /* 8c09293c  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x24u);
                /* 8c09293e  mov #16,r0 */
                r0 = 0x10u;
                /* 8c092940  fsub fr3,fr1 */
                /* 8c092942  fmul fr2,fr1 */
                fr1 = (fr1 - fr3) * fr2;
                /* 8c092944  fldi0 fr2 */
                /* 8c092946  fcmp/gt fr1,fr2 */
                t = (0.0f) > fr1;
                /* 8c092948  bf/s 0x8c092950; 8c09294a  fmov.s fr1,@(r0,r15) */
                wrf32(r0 + r15, fr1);
                if (!t) {
                    /* 8c092950  mov r13,r4 */
                    /* 8c092952  mov.w @(0x8c092970),r5 */
                    /* 8c092954  mov r15,r7 */
                    /* 8c092956  add #92,r7 */
                    r7 = r15 + 92u;
                    /* 8c092958  add r15,r5 */
                    r5 = 0x98u + r15;
                    /* 8c09295a  mov r7,r6 */
                    /* 8c09295c  mov #16,r0 */
                    r0 = 0x10u;
                    /* 8c09295e  add #8,r6 */
                    r6 = r7 + 8u;
                    /* 8c092960  fmov.s fr1,@(r0,r15) */
                    wrf32(r0 + r15, fr1);
                    /* 8c092962  fmov.s @r4+,fr9 */
                    fr9 = rdf32(r13);
                    r4 = r13 + 4u;
                    /* 8c092964  fmov.s @r5+,fr6 */
                    fr6 = rdf32(r5);
                    r5 += 4u;
                    /* 8c092966  fmov.s @r4+,fr8 */
                    fr8 = rdf32(r4);
                    r4 += 4u;
                    /* 8c092968  fmov.s @r4,fr5 */
                    fr5 = rdf32(r4);
                    /* 8c09296a  bra 0x8c092984; 8c09296c  nop */
                    /* 8c092984  fmov.s @r5+,fr7 */
                    fr7 = rdf32(r5);
                    r5 += 4u;
                    /* 8c092986  mov r15,r4 */
                    /* 8c092988  fmov fr1,fr0 */
                    fr0 = fr1;
                    /* 8c09298a  fmac fr0,fr6,fr9 */
                    fr9 = sh4_fmac(fr0, fr6, fr9);
                    /* 8c09298c  fmov.s @r5,fr4 */
                    fr4 = rdf32(r5);
                    /* 8c09298e  fmac fr0,fr7,fr8 */
                    fr8 = sh4_fmac(fr0, fr7, fr8);
                    /* 8c092990  add #92,r4 */
                    r4 = r15 + 92u;
                    /* 8c092992  mov r12,r5 */
                    /* 8c092994  fmac fr0,fr4,fr5 */
                    fr5 = sh4_fmac(fr0, fr4, fr5);
                    /* 8c092996  fmov.s fr5,@r6 */
                    wrf32(r6, fr5);
                    /* 8c092998  fmov.s fr8,@-r6 */
                    r6 -= 4u;
                    wrf32(r6, fr8);
                    /* 8c09299a  fmov.s fr9,@r7 */
                    wrf32(r7, fr9);
                    /* 8c09299c  fmov.s @r4+,fr8 */
                    fr8 = rdf32(r4);
                    r4 += 4u;
                    /* 8c09299e  fmov.s @r5+,fr6 */
                    fr6 = rdf32(r12);
                    r5 = r12 + 4u;
                    /* 8c0929a0  fmov.s @r4+,fr9 */
                    fr9 = rdf32(r4);
                    r4 += 4u;
                    /* 8c0929a2  fmov.s @r5+,fr7 */
                    fr7 = rdf32(r5);
                    r5 += 4u;
                    /* 8c0929a4  fsub fr6,fr8 */
                    fr8 = fr8 - fr6;
                    /* 8c0929a6  fmov.s @r4,fr5 */
                    fr5 = rdf32(r4);
                    /* 8c0929a8  fmov.s @r5,fr4 */
                    fr4 = rdf32(r5);
                    /* 8c0929aa  fsub fr7,fr9 */
                    fr9 = fr9 - fr7;
                    /* 8c0929ac  mov.w @(0x8c092b00),r7 */
                    /* 8c0929ae  fsub fr4,fr5 */
                    fr5 = fr5 - fr4;
                    /* 8c0929b0  mov.w @(0x8c092b02),r5 */
                    /* 8c0929b2  add r15,r7 */
                    r7 = 0x8cu + r15;
                    /* 8c0929b4  mov.w @(0x8c092b00),r4 */
                    r4 = 0x8cu;
                    /* 8c0929b6  mov r7,r6 */
                    /* 8c0929b8  add #8,r6 */
                    r6 = r7 + 8u;
                    /* 8c0929ba  add r15,r5 */
                    r5 = 0xa4u + r15;
                    /* 8c0929bc  fmov.s fr5,@r6 */
                    wrf32(r6, fr5);
                    /* 8c0929be  fmov.s fr9,@-r6 */
                    r6 -= 4u;
                    wrf32(r6, fr9);
                    /* 8c0929c0  fmov.s fr8,@r7 */
                    wrf32(r7, fr8);
                    /* 8c0929c2  jsr @r11; 8c0929c4  add r15,r4 */
                    r4 += r15;
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    r0 = tc_call(r11, &a);
                    fr0 = u2f(r0);
                    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c0929c6  fldi0 fr3 */
                    fr3 = 0.0f;
                    /* 8c0929c8  fmov fr0,fr4 */
                    fr4 = fr0;
                    /* 8c0929ca  fcmp/gt fr3,fr4 */
                    /* 8c0929cc  bf 0x8c092a1e */
                    /* 8c0929ce  mov #60,r0 */
                    /* 8c0929d0  fmov.s @(r0,r15),fr2 */
                    /* 8c0929d2  fcmp/gt fr4,fr2 */
                    /* 8c0929d4  bf 0x8c092a1e */
                    if (fr4 > fr3 && rdf32(r15 + 0x3cu) > fr4) {
                        /* 8c0929d6  mov r15,r4 */
                        /* 8c0929d8  add #92,r4 */
                        r4 = r15 + 92u;
                        /* 8c0929da  mov r10,r6 */
                        /* 8c0929dc  fmov.s @r4+,fr8 */
                        fr8 = rdf32(r4);
                        r4 += 4u;
                        /* 8c0929de  fmov.s @r6+,fr6 */
                        fr6 = rdf32(r10);
                        r6 = r10 + 4u;
                        /* 8c0929e0  fmov.s @r4+,fr9 */
                        fr9 = rdf32(r4);
                        r4 += 4u;
                        /* 8c0929e2  fmov.s @r6+,fr7 */
                        fr7 = rdf32(r6);
                        r6 += 4u;
                        /* 8c0929e4  fsub fr6,fr8 */
                        fr8 = fr8 - fr6;
                        /* 8c0929e6  fmov.s @r4,fr5 */
                        fr5 = rdf32(r4);
                        /* 8c0929e8  fmov.s @r6,fr4 */
                        fr4 = rdf32(r6);
                        /* 8c0929ea  fsub fr7,fr9 */
                        fr9 = fr9 - fr7;
                        /* 8c0929ec  mov.w @(0x8c092b00),r7 */
                        /* 8c0929ee  fsub fr4,fr5 */
                        fr5 = fr5 - fr4;
                        /* 8c0929f0  mov.w @(0x8c092b00),r4 */
                        r4 = 0x8cu;
                        /* 8c0929f2  add r15,r7 */
                        r7 = 0x8cu + r15;
                        /* 8c0929f4  mov r7,r5 */
                        /* 8c0929f6  add #8,r5 */
                        r5 = r7 + 8u;
                        /* 8c0929f8  fmov.s fr5,@r5 */
                        wrf32(r5, fr5);
                        /* 8c0929fa  fmov.s fr9,@-r5 */
                        r5 -= 4u;
                        wrf32(r5, fr9);
                        /* 8c0929fc  fmov.s fr8,@r7 */
                        wrf32(r7, fr8);
                        /* 8c0929fe  mov.l @(24,r15),r5 */
                        r5 = rd32(r15 + 24u);
                        /* 8c092a00  jsr @r11; 8c092a02  add r15,r4 */
                        r4 += r15;
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = 0;
                        a.r[3] = r7;
                        r0 = tc_call(r11, &a);
                        fr0 = u2f(r0);
                        r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c092a04  fmov.s @r9,fr3 */
                        fr3 = rdf32(r9);
                        /* 8c092a06  fmov fr0,fr4 */
                        fr4 = fr0;
                        /* 8c092a08  fcmp/gt fr4,fr3 */
                        /* 8c092a0a  bf 0x8c092a1e */
                        if (fr3 > fr4) {
                            /* 8c092a0c  mov r15,r2 */
                            /* 8c092a0e  add #92,r2 */
                            r2 = r15 + 92u;
                            /* 8c092a10  fmov.s fr4,@r9 */
                            wrf32(r9, fr4);
                            /* 8c092a12  mov.l @r2,r3 */
                            r3 = rd32(r2);
                            /* 8c092a14  mov.l @(4,r2),r1 */
                            r1 = rd32(r2 + 4u);
                            /* 8c092a16  mov.l r3,@r8 */
                            wr32(r8, r3);
                            /* 8c092a18  mov.l r1,@(4,r8) */
                            wr32(r8 + 4u, r1);
                            /* 8c092a1a  mov.l @(8,r2),r3 */
                            /* 8c092a1c  mov.l r3,@(8,r8) */
                            wr32(r8 + 8u, rd32(r2 + 8u));
                        }
                    }
                    /* 8c092a1e  mov #36,r0 */
                    /* 8c092a20  fmov.s @(r0,r15),fr3 */
                    /* 8c092a22  mov #72,r0 */
                    /* 8c092a24  fmov.s @(r0,r15),fr2 */
                    /* 8c092a26  mov #8,r0 */
                    /* 8c092a28  fneg fr3 */
                    /* 8c092a2a  fsub fr2,fr3 */
                    fr3 = (-rdf32(r15 + 0x24u)) - rdf32(r15 + 0x48u);
                    /* 8c092a2c  fmov.s @(r0,r15),fr1 */
                    fr1 = rdf32(r15 + 0x8u);
                    /* 8c092a2e  fldi0 fr2 */
                    fr2 = 0.0f;
                    /* 8c092a30  mov #4,r0 */
                    r0 = 0x4u;
                    /* 8c092a32  fmul fr1,fr3 */
                    fr3 = fr3 * fr1;
                    /* 8c092a34  fcmp/gt fr3,fr2 */
                    t = fr2 > fr3;
                    /* 8c092a36  bt/s 0x8c092aec; 8c092a38  fmov.s fr3,@(r0,r15) */
                    wrf32(r0 + r15, fr3);
                    if (!t) {
                        /* 8c092a3a  mov.w @(0x8c092b04),r6 */
                        /* 8c092a3c  mov r13,r4 */
                        /* 8c092a3e  fmov.s @r4+,fr8 */
                        fr8 = rdf32(r13);
                        r4 = r13 + 4u;
                        /* 8c092a40  mov #4,r0 */
                        /* 8c092a42  add r15,r6 */
                        r6 = 0x98u + r15;
                        /* 8c092a44  fmov.s @(r0,r15),fr0 */
                        fr0 = rdf32(r15 + 0x4u);
                        /* 8c092a46  fmov.s @r6+,fr7 */
                        fr7 = rdf32(r6);
                        r6 += 4u;
                        /* 8c092a48  mov r15,r7 */
                        /* 8c092a4a  fmov.s @r4+,fr9 */
                        fr9 = rdf32(r4);
                        r4 += 4u;
                        /* 8c092a4c  add #80,r7 */
                        r7 = r15 + 80u;
                        /* 8c092a4e  fmov.s @r6+,fr6 */
                        fr6 = rdf32(r6);
                        r6 += 4u;
                        /* 8c092a50  fmac fr0,fr7,fr8 */
                        fr8 = sh4_fmac(fr0, fr7, fr8);
                        /* 8c092a52  fmov.s @r4,fr5 */
                        fr5 = rdf32(r4);
                        /* 8c092a54  mov r7,r5 */
                        /* 8c092a56  fmov.s @r6,fr4 */
                        fr4 = rdf32(r6);
                        /* 8c092a58  fmac fr0,fr6,fr9 */
                        fr9 = sh4_fmac(fr0, fr6, fr9);
                        /* 8c092a5a  add #8,r5 */
                        r5 = r7 + 8u;
                        /* 8c092a5c  mov r15,r4 */
                        /* 8c092a5e  fmac fr0,fr4,fr5 */
                        fr5 = sh4_fmac(fr0, fr4, fr5);
                        /* 8c092a60  add #80,r4 */
                        r4 = r15 + 80u;
                        /* 8c092a62  mov r12,r6 */
                        /* 8c092a64  fmov.s fr5,@r5 */
                        wrf32(r5, fr5);
                        /* 8c092a66  fmov.s fr9,@-r5 */
                        r5 -= 4u;
                        wrf32(r5, fr9);
                        /* 8c092a68  fmov.s fr8,@r7 */
                        wrf32(r7, fr8);
                        /* 8c092a6a  fmov.s @r4+,fr9 */
                        fr9 = rdf32(r4);
                        r4 += 4u;
                        /* 8c092a6c  mov.w @(0x8c092b00),r7 */
                        /* 8c092a6e  fmov.s @r4+,fr8 */
                        fr8 = rdf32(r4);
                        r4 += 4u;
                        /* 8c092a70  add r15,r7 */
                        r7 = 0x8cu + r15;
                        /* 8c092a72  fmov.s @r6+,fr6 */
                        fr6 = rdf32(r12);
                        r6 = r12 + 4u;
                        /* 8c092a74  fmov.s @r4,fr5 */
                        fr5 = rdf32(r4);
                        /* 8c092a76  mov r7,r5 */
                        /* 8c092a78  add #8,r5 */
                        r5 = r7 + 8u;
                        /* 8c092a7a  fmov.s @r6+,fr7 */
                        fr7 = rdf32(r6);
                        r6 += 4u;
                        /* 8c092a7c  fsub fr6,fr9 */
                        fr9 = fr9 - fr6;
                        /* 8c092a7e  mov.w @(0x8c092b00),r4 */
                        r4 = 0x8cu;
                        /* 8c092a80  fmov.s @r6,fr4 */
                        fr4 = rdf32(r6);
                        /* 8c092a82  fsub fr7,fr8 */
                        fr8 = fr8 - fr7;
                        /* 8c092a84  fsub fr4,fr5 */
                        fr5 = fr5 - fr4;
                        /* 8c092a86  fmov.s fr5,@r5 */
                        wrf32(r5, fr5);
                        /* 8c092a88  fmov.s fr8,@-r5 */
                        r5 -= 4u;
                        wrf32(r5, fr8);
                        /* 8c092a8a  mov.w @(0x8c092b02),r5 */
                        /* 8c092a8c  fmov.s fr9,@r7 */
                        wrf32(r7, fr9);
                        /* 8c092a8e  add r15,r5 */
                        r5 = 0xa4u + r15;
                        /* 8c092a90  jsr @r11; 8c092a92  add r15,r4 */
                        r4 += r15;
                        a.r[0] = r4;
                        a.r[1] = r5;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        r0 = tc_call(r11, &a);
                        fr0 = u2f(r0);
                        r10 = sh4_r(10); r11 = sh4_r(11);
                        /* 8c092a94  fldi0 fr3 */
                        fr3 = 0.0f;
                        /* 8c092a96  fmov fr0,fr4 */
                        fr4 = fr0;
                        /* 8c092a98  fcmp/gt fr3,fr4 */
                        /* 8c092a9a  bf 0x8c092aec */
                        /* 8c092a9c  mov #60,r0 */
                        /* 8c092a9e  fmov.s @(r0,r15),fr2 */
                        /* 8c092aa0  fcmp/gt fr4,fr2 */
                        /* 8c092aa2  bf 0x8c092aec */
                        if (fr4 > fr3 && rdf32(r15 + 0x3cu) > fr4) {
                            /* 8c092aa4  mov r15,r4 */
                            /* 8c092aa6  add #80,r4 */
                            r4 = r15 + 80u;
                            /* 8c092aa8  mov r10,r6 */
                            /* 8c092aaa  fmov.s @r4+,fr8 */
                            fr8 = rdf32(r4);
                            r4 += 4u;
                            /* 8c092aac  fmov.s @r6+,fr6 */
                            fr6 = rdf32(r10);
                            r6 = r10 + 4u;
                            /* 8c092aae  fmov.s @r4+,fr9 */
                            fr9 = rdf32(r4);
                            r4 += 4u;
                            /* 8c092ab0  fmov.s @r6+,fr7 */
                            fr7 = rdf32(r6);
                            r6 += 4u;
                            /* 8c092ab2  fsub fr6,fr8 */
                            fr8 = fr8 - fr6;
                            /* 8c092ab4  fmov.s @r4,fr5 */
                            fr5 = rdf32(r4);
                            /* 8c092ab6  fmov.s @r6,fr4 */
                            fr4 = rdf32(r6);
                            /* 8c092ab8  fsub fr7,fr9 */
                            fr9 = fr9 - fr7;
                            /* 8c092aba  mov.w @(0x8c092b00),r7 */
                            /* 8c092abc  fsub fr4,fr5 */
                            fr5 = fr5 - fr4;
                            /* 8c092abe  mov.w @(0x8c092b00),r4 */
                            r4 = 0x8cu;
                            /* 8c092ac0  add r15,r7 */
                            r7 = 0x8cu + r15;
                            /* 8c092ac2  mov r7,r5 */
                            /* 8c092ac4  add #8,r5 */
                            r5 = r7 + 8u;
                            /* 8c092ac6  fmov.s fr5,@r5 */
                            wrf32(r5, fr5);
                            /* 8c092ac8  fmov.s fr9,@-r5 */
                            r5 -= 4u;
                            wrf32(r5, fr9);
                            /* 8c092aca  fmov.s fr8,@r7 */
                            wrf32(r7, fr8);
                            /* 8c092acc  mov.l @(24,r15),r5 */
                            r5 = rd32(r15 + 24u);
                            /* 8c092ace  jsr @r11; 8c092ad0  add r15,r4 */
                            r4 += r15;
                            a.r[0] = r4;
                            a.r[1] = r5;
                            a.r[2] = 0;
                            a.r[3] = r7;
                            r0 = tc_call(r11, &a);
                            fr0 = u2f(r0);
                            r8 = sh4_r(8); r9 = sh4_r(9);
                            /* 8c092ad2  fmov.s @r9,fr3 */
                            fr3 = rdf32(r9);
                            /* 8c092ad4  fmov fr0,fr4 */
                            fr4 = fr0;
                            /* 8c092ad6  fcmp/gt fr4,fr3 */
                            /* 8c092ad8  bf 0x8c092aec */
                            if (fr3 > fr4) {
                                /* 8c092ada  mov r15,r2 */
                                /* 8c092adc  add #80,r2 */
                                r2 = r15 + 80u;
                                /* 8c092ade  fmov.s fr4,@r9 */
                                wrf32(r9, fr4);
                                /* 8c092ae0  mov.l @r2,r3 */
                                r3 = rd32(r2);
                                /* 8c092ae2  mov.l @(4,r2),r1 */
                                r1 = rd32(r2 + 4u);
                                /* 8c092ae4  mov.l r3,@r8 */
                                wr32(r8, r3);
                                /* 8c092ae6  mov.l r1,@(4,r8) */
                                wr32(r8 + 4u, r1);
                                /* 8c092ae8  mov.l @(8,r2),r3 */
                                /* 8c092aea  mov.l r3,@(8,r8) */
                                wr32(r8 + 8u, rd32(r2 + 8u));
                            }
                        }
                    }
                } else {
                    /* 8c09294c  bra 0x8c092aec; 8c09294e  nop */
                }
            } else {
                /* 8c092922  bra 0x8c092aec; 8c092924  nop */
            }
        } else {
            /* 8c092914  bra 0x8c092aec; 8c092916  nop */
        }
    } while (0);
    /* 8c092aec  mov.w @(0x8c092b06),r1 */
    /* 8c092aee  add r1,r15 */
    r15 += 0xb0u;
    /* 8c092af0  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c092af2  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c092af4  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c092af6  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c092af8  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c092afa  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c092afc  rts; 8c092afe  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
