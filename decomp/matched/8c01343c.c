#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }
static f32 f_abs(f32 x) { return u2f(f2u(x) & 0x7fffffffu); }
/* A denormal as the SH-4's FPU reads it (FPSCR.DN=1): a signed zero. */
static f32 f_dn(f32 x) { u32 u = f2u(x); return (u & 0x7f800000u) ? x : u2f(u & 0x80000000u); }

void fn_8c01343c(s32 param_r4)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c01343c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c01343e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c013440  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c013442  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c013444  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c013446  add #-60,r15 */
    r15 -= 60u;
    /* 8c013448  mov #100,r0 */
    /* 8c01344a  mov.w @(0x8c013490),r3 */
    /* 8c01344c  mov.l @(r0,r4),r2 */
    /* 8c01344e  tst r3,r2 */
    /* 8c013450  bf 0x8c013456 */
    if ((rd32(r4 + 0x64u) & 0x2000u) == 0) {
        /* 8c013452  bra 0x8c013714; 8c013454  nop */
    } else {
        /* 8c013456  mov.w @(0x8c013492),r0 */
        /* 8c013458  mov.l @(0x8c013498),r2 */
        /* 8c01345a  mov.l @(r0,r4),r5 */
        r5 = rd32(r4 + 0x108u);
        /* 8c01345c  add #4,r0 */
        /* 8c01345e  mov.l @(r0,r4),r11 */
        r11 = rd32(r4 + 0x10cu);
        /* 8c013460  mov r15,r4 */
        r4 = r15;
        /* 8c013462  mov r5,r12 */
        /* 8c013464  mov.l @(56,r5),r13 */
        r13 = rd32(r5 + 56u);
        /* 8c013466  add #84,r12 */
        r12 = r5 + 84u;
        /* 8c013468  mov.l r5,@(20,r15) */
        wr32(r15 + 20u, r5);
        /* 8c01346a  jsr @r2; 8c01346c  add #24,r4 */
        r4 += 24u;
        sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c062e1eu, &a);
        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c01346e  mov.w @(0x8c013494),r4 */
        /* 8c013470  mov #12,r0 */
        /* 8c013472  add r11,r4 */
        r4 = 0x174u + r11;
        /* 8c013474  fmov.s @(r0,r4),fr3 */
        fr3 = rdf32(r4 + 0xcu);
        /* 8c013476  mov #8,r0 */
        /* 8c013478  fmov.s @(r0,r4),fr2 */
        fr2 = rdf32(r4 + 0x8u);
        /* 8c01347a  fcmp/gt fr3,fr2 */
        /* 8c01347c  bf 0x8c013488 */
        if (fr2 > fr3) {
            /* 8c01347e  fldi1 fr3 */
            fr3 = 1.0f;
            /* 8c013480  mov #8,r0 */
            r0 = 0x8u;
            /* 8c013482  fneg fr3 */
            fr3 = -fr3;
            /* 8c013484  bra 0x8c0134a2; 8c013486  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
        } else {
            /* 8c013488  fcmp/gt fr2,fr3 */
            /* 8c01348a  bf 0x8c01349c */
            if (fr3 > fr2) {
                /* 8c01348c  bra 0x8c01349e; 8c01348e  fldi1 fr3 */
                fr3 = 1.0f;
            } else {
                /* 8c01349c  fldi0 fr3 */
                fr3 = 0.0f;
            }
            /* 8c01349e  mov #8,r0 */
            r0 = 0x8u;
            /* 8c0134a0  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
        }
        /* 8c0134a2  mova @(0x8c01351c),r0 */
        /* 8c0134a4  mov r15,r5 */
        /* 8c0134a6  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c01351cu);
        /* 8c0134a8  mov r12,r4 */
        r4 = r12;
        /* 8c0134aa  mov.w @(0x8c013518),r0 */
        r0 = 0x146cu;
        /* 8c0134ac  add #36,r5 */
        r5 = r15 + 36u;
        /* 8c0134ae  mov.l @(0x8c013520),r10 */
        r10 = 0x8c0612ccu;
        /* 8c0134b0  fmov.s @(r0,r13),fr2 */
        /* 8c0134b2  fmul fr3,fr2 */
        fr2 = rdf32(r13 + 0x146cu) * fr3;
        /* 8c0134b4  fmov.s fr2,@(r0,r13) */
        wrf32(r0 + r13, fr2);
        /* 8c0134b6  add #4,r0 */
        r0 = 0x1470u;
        /* 8c0134b8  fmov.s @(r0,r13),fr2 */
        /* 8c0134ba  fmul fr3,fr2 */
        fr2 = rdf32(r13 + 0x1470u) * fr3;
        /* 8c0134bc  fmov.s fr2,@(r0,r13) */
        wrf32(r0 + r13, fr2);
        /* 8c0134be  jsr @r10; 8c0134c0  add #108,r4 */
        r4 += 108u;
        sh4_set_r(10, r10);
        a.r[0] = r4;
        a.r[1] = r5;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c0612ccu, &a);
        fr0 = u2f(r0);
        r12 = sh4_r(12);
        /* 8c0134c2  mov.l @(0x8c013524),r3 */
        /* 8c0134c4  mov #16,r0 */
        r0 = 0x10u;
        /* 8c0134c6  mov r12,r4 */
        r4 = r12;
        /* 8c0134c8  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c0134ca  jsr @r3; 8c0134cc  add #84,r4 */
        r4 += 84u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c0612e4u, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c0134ce  fsqrt fr0 */
        fr0 = sh4_fsqrt_rm(fr0);
        /* 8c0134d0  mov.w @(0x8c01351a),r0 */
        /* 8c0134d2  fldi0 fr2 */
        fr2 = 0.0f;
        /* 8c0134d4  fmov.s @(r0,r11),fr3 */
        /* 8c0134d6  mov #16,r0 */
        /* 8c0134d8  fmov fr0,fr4 */
        /* 8c0134da  fdiv fr3,fr4 */
        /* 8c0134dc  fmov.s @(r0,r15),fr3 */
        /* 8c0134de  mova @(0x8c013528),r0 */
        /* 8c0134e0  fabs fr3 */
        /* 8c0134e2  fmul fr3,fr4 */
        /* 8c0134e4  fmov.s @r0,fr3 */
        /* 8c0134e6  fmul fr3,fr4 */
        fr4 = ((fr0 / rdf32(r11 + 0x2d0u)) * f_abs(rdf32(r15 + 0x10u))) * rdf32(0x8c013528u);
        /* 8c0134e8  fcmp/gt fr4,fr2 */
        t = fr2 > fr4;
        /* 8c0134ea  bf/s 0x8c0134f0; 8c0134ec  fldi1 fr3 */
        fr3 = 1.0f;
        if (t) {
            /* 8c0134ee  fmov fr2,fr4 */
            fr4 = fr2;
        }
        /* 8c0134f0  fcmp/gt fr3,fr4 */
        /* 8c0134f2  bf 0x8c0134f6 */
        if (fr4 > fr3) {
            /* 8c0134f4  fmov fr3,fr4 */
            fr4 = fr3;
        }
        /* 8c0134f6  mova @(0x8c01351c),r0 */
        /* 8c0134f8  fldi0 fr2 */
        fr2 = 0.0f;
        /* 8c0134fa  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c01351cu);
        /* 8c0134fc  mov #12,r0 */
        r0 = 0xcu;
        /* 8c0134fe  fmul fr3,fr4 */
        fr4 = fr4 * f_dn(fr3);
        /* 8c013500  fmov.s fr4,@(r0,r15) */
        wrf32(r0 + r15, fr4);
        /* 8c013502  mov #16,r0 */
        /* 8c013504  fmov.s @(r0,r15),fr1 */
        /* 8c013506  fcmp/gt fr1,fr2 */
        /* 8c013508  bf 0x8c01352c */
        if (fr2 > rdf32(r15 + 0x10u)) {
            /* 8c01350a  mov #12,r0 */
            /* 8c01350c  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0xcu);
            /* 8c01350e  mov.w @(0x8c013518),r0 */
            r0 = 0x146cu;
            /* 8c013510  fmov.s @(r0,r13),fr1 */
            /* 8c013512  fadd fr3,fr1 */
            fr1 = rdf32(r13 + 0x146cu) + fr3;
            /* 8c013514  bra 0x8c013548; 8c013516  fmov.s fr1,@(r0,r13) */
            wrf32(r0 + r13, fr1);
        } else {
            /* 8c01352c  mov r15,r5 */
            /* 8c01352e  mov r12,r4 */
            r4 = r12;
            /* 8c013530  add #36,r5 */
            r5 = r15 + 36u;
            /* 8c013532  jsr @r10; 8c013534  add #108,r4 */
            r4 += 108u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            a.fr[2] = 0;
            r0 = tc_call(r10, &a);
            fr0 = u2f(r0);
            r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c013536  fldi0 fr3 */
            /* 8c013538  fcmp/gt fr3,fr0 */
            /* 8c01353a  bf 0x8c013548 */
            if (fr0 > (0.0f)) {
                /* 8c01353c  mov #12,r0 */
                /* 8c01353e  fmov.s @(r0,r15),fr2 */
                fr2 = rdf32(r15 + 0xcu);
                /* 8c013540  mov.w @(0x8c01360c),r0 */
                r0 = 0x1470u;
                /* 8c013542  fmov.s @(r0,r13),fr1 */
                /* 8c013544  fadd fr2,fr1 */
                fr1 = rdf32(r13 + 0x1470u) + fr2;
                /* 8c013546  fmov.s fr1,@(r0,r13) */
                wrf32(r0 + r13, fr1);
            }
        }
        /* 8c013548  mova @(0x8c013614),r0 */
        /* 8c01354a  mov r15,r5 */
        /* 8c01354c  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c013614u);
        /* 8c01354e  mov r12,r4 */
        r4 = r12;
        /* 8c013550  mov.w @(0x8c01360e),r0 */
        r0 = 0x1474u;
        /* 8c013552  add #24,r5 */
        r5 = r15 + 24u;
        /* 8c013554  fmov.s @(r0,r13),fr3 */
        /* 8c013556  fmul fr4,fr3 */
        fr3 = rdf32(r13 + 0x1474u) * fr4;
        /* 8c013558  fmov.s fr3,@(r0,r13) */
        wrf32(r0 + r13, fr3);
        /* 8c01355a  add #4,r0 */
        r0 = 0x1478u;
        /* 8c01355c  fmov.s @(r0,r13),fr3 */
        /* 8c01355e  fmul fr4,fr3 */
        fr3 = rdf32(r13 + 0x1478u) * fr4;
        /* 8c013560  fmov.s fr3,@(r0,r13) */
        wrf32(r0 + r13, fr3);
        /* 8c013562  mova @(0x8c013618),r0 */
        /* 8c013564  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c013618u);
        /* 8c013566  mov.w @(0x8c013610),r0 */
        r0 = 0x1464u;
        /* 8c013568  fmov.s @(r0,r13),fr3 */
        /* 8c01356a  fmul fr4,fr3 */
        fr3 = rdf32(r13 + 0x1464u) * fr4;
        /* 8c01356c  fmov.s fr3,@(r0,r13) */
        wrf32(r0 + r13, fr3);
        /* 8c01356e  add #4,r0 */
        r0 = 0x1468u;
        /* 8c013570  fmov.s @(r0,r13),fr3 */
        /* 8c013572  fmul fr4,fr3 */
        fr3 = rdf32(r13 + 0x1468u) * fr4;
        /* 8c013574  fmov.s fr3,@(r0,r13) */
        wrf32(r0 + r13, fr3);
        /* 8c013576  jsr @r10; 8c013578  add #108,r4 */
        r4 += 108u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(r10, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r12 = sh4_r(12);
        /* 8c01357a  mova @(0x8c01361c),r0 */
        /* 8c01357c  fldi1 fr2 */
        fr2 = 1.0f;
        /* 8c01357e  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c01361cu);
        /* 8c013580  mov #4,r0 */
        r0 = 0x4u;
        /* 8c013582  fmul fr3,fr0 */
        fr0 = fr0 * fr3;
        /* 8c013584  fcmp/gt fr2,fr0 */
        t = fr0 > fr2;
        /* 8c013586  bf/s 0x8c013590; 8c013588  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        if (t) {
            /* 8c01358a  mov #4,r0 */
            r0 = 0x4u;
            /* 8c01358c  fldi1 fr2 */
            fr2 = 1.0f;
            /* 8c01358e  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
        }
        /* 8c013590  mov #4,r0 */
        /* 8c013592  fldi1 fr3 */
        fr3 = 1.0f;
        /* 8c013594  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x4u);
        /* 8c013596  fneg fr3 */
        fr3 = -fr3;
        /* 8c013598  fcmp/gt fr2,fr3 */
        /* 8c01359a  bf 0x8c0135a0 */
        if (fr3 > fr2) {
            /* 8c01359c  mov #4,r0 */
            r0 = 0x4u;
            /* 8c01359e  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
        }
        /* 8c0135a0  mov r15,r5 */
        /* 8c0135a2  mov r12,r4 */
        r4 = r12;
        /* 8c0135a4  add #36,r5 */
        r5 = r15 + 36u;
        /* 8c0135a6  jsr @r10; 8c0135a8  add #84,r4 */
        r4 += 84u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(r10, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c0135aa  mova @(0x8c013620),r0 */
        /* 8c0135ac  fmov fr0,fr3 */
        /* 8c0135ae  fmov.s @r0,fr2 */
        /* 8c0135b0  fabs fr3 */
        /* 8c0135b2  fmul fr2,fr3 */
        fr3 = f_abs(fr0) * rdf32(0x8c013620u);
        /* 8c0135b4  fldi1 fr1 */
        fr1 = 1.0f;
        /* 8c0135b6  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c0135b8  fcmp/gt fr1,fr3 */
        t = fr3 > fr1;
        /* 8c0135ba  bf/s 0x8c0135c2; 8c0135bc  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
        if (t) {
            /* 8c0135be  fldi1 fr3 */
            fr3 = 1.0f;
            /* 8c0135c0  fmov.s fr3,@r15 */
            wrf32(r15, fr3);
        }
        /* 8c0135c2  fldi0 fr3 */
        /* 8c0135c4  fcmp/gt fr3,fr4 */
        t = fr4 > (0.0f);
        /* 8c0135c6  mova @(0x8c013624),r0 */
        r0 = 0x8c013624u;
        /* 8c0135c8  bf/s 0x8c01362c; 8c0135ca  fmov.s @r0,fr5 */
        fr5 = rdf32(r0);
        if (t) {
            /* 8c0135cc  mov #4,r0 */
            /* 8c0135ce  fldi1 fr1 */
            fr1 = 1.0f;
            /* 8c0135d0  fmov.s @(r0,r15),fr6 */
            fr6 = rdf32(r15 + 0x4u);
            /* 8c0135d2  fmov.s @r15,fr0 */
            fr0 = rdf32(r15);
            /* 8c0135d4  fmov fr6,fr2 */
            /* 8c0135d6  fabs fr2 */
            /* 8c0135d8  fneg fr2 */
            /* 8c0135da  fadd fr1,fr2 */
            fr2 = (-f_abs(fr6)) + fr1;
            /* 8c0135dc  mov.w @(0x8c01360e),r0 */
            r0 = 0x1474u;
            /* 8c0135de  fmov fr6,fr4 */
            fr4 = fr6;
            /* 8c0135e0  fmul fr2,fr0 */
            fr0 = fr0 * fr2;
            /* 8c0135e2  fmov.s fr0,@r15 */
            wrf32(r15, fr0);
            /* 8c0135e4  fmov.s @r15,fr3 */
            /* 8c0135e6  fmov.s @(r0,r13),fr2 */
            /* 8c0135e8  fmov fr5,fr0 */
            /* 8c0135ea  fmac fr0,fr3,fr2 */
            fr2 = sh4_fmac(fr5, rdf32(r15), rdf32(r13 + 0x1474u));
            /* 8c0135ec  fmov.s fr2,@(r0,r13) */
            wrf32(r0 + r13, fr2);
            /* 8c0135ee  mova @(0x8c013628),r0 */
            /* 8c0135f0  fldi0 fr2 */
            /* 8c0135f2  fcmp/gt fr2,fr6 */
            t = fr6 > (0.0f);
            /* 8c0135f4  fmov.s @r0,fr3 */
            fr3 = rdf32(0x8c013628u);
            /* 8c0135f6  bf/s 0x8c013600; 8c0135f8  fmul fr3,fr4 */
            fr4 = fr4 * fr3;
            if (t) {
                /* 8c0135fa  mov.w @(0x8c013610),r0 */
                r0 = 0x1464u;
                /* 8c0135fc  bra 0x8c013604; 8c0135fe  nop */
            } else {
                /* 8c013600  mov.w @(0x8c013612),r0 */
                r0 = 0x1468u;
                /* 8c013602  fneg fr4 */
                fr4 = -fr4;
            }
            /* 8c013604  fmov.s @(r0,r13),fr1 */
            /* 8c013606  fadd fr4,fr1 */
            fr1 = rdf32(r0 + r13) + fr4;
            /* 8c013608  bra 0x8c013638; 8c01360a  fmov.s fr1,@(r0,r13) */
            wrf32(r0 + r13, fr1);
        } else {
            /* 8c01362c  mov.w @(0x8c013722),r0 */
            r0 = 0x1478u;
            /* 8c01362e  fmov.s @r15,fr2 */
            /* 8c013630  fmov.s @(r0,r13),fr1 */
            /* 8c013632  fmov fr5,fr0 */
            /* 8c013634  fmac fr0,fr2,fr1 */
            fr1 = sh4_fmac(fr5, rdf32(r15), rdf32(r13 + 0x1478u));
            /* 8c013636  fmov.s fr1,@(r0,r13) */
            wrf32(r0 + r13, fr1);
        }
        /* 8c013638  mov r15,r5 */
        /* 8c01363a  mov r12,r4 */
        r4 = r12;
        /* 8c01363c  add #48,r5 */
        r5 = r15 + 48u;
        /* 8c01363e  jsr @r10; 8c013640  add #84,r4 */
        r4 += 84u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        r0 = tc_call(r10, &a);
        fr0 = u2f(r0);
        r11 = sh4_r(11); r13 = sh4_r(13);
        /* 8c013642  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c013644  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c013646  fcmp/gt fr3,fr4 */
        t = fr4 > fr3;
        /* 8c013648  bf/s 0x8c013652; 8c01364a  fldi0 fr3 */
        fr3 = 0.0f;
        if (t) {
            /* 8c01364c  mov.w @(0x8c013724),r0 */
            /* 8c01364e  fmov.s @(r0,r11),fr2 */
            /* 8c013650  fdiv fr2,fr4 */
            fr4 = fr4 / rdf32(r11 + 0x2d0u);
        }
        /* 8c013652  fcmp/gt fr4,fr3 */
        /* 8c013654  bf 0x8c01366e */
        if (fr3 > fr4) {
            /* 8c013656  mov.w @(0x8c013726),r0 */
            /* 8c013658  fmov.s @(r0,r11),fr2 */
            fr2 = rdf32(r11 + 0x2ccu);
            /* 8c01365a  mov #8,r0 */
            /* 8c01365c  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x8u);
            /* 8c01365e  fdiv fr2,fr4 */
            fr4 = fr4 / fr2;
            /* 8c013660  fldi1 fr2 */
            /* 8c013662  fneg fr2 */
            fr2 = -(1.0f);
            /* 8c013664  fcmp/eq fr2,fr1 */
            /* 8c013666  bf 0x8c01366e */
            if (fr1 == fr2) {
                /* 8c013668  mova @(0x8c013730),r0 */
                /* 8c01366a  fmov.s @r0,fr3 */
                /* 8c01366c  fmul fr3,fr4 */
                fr4 = fr4 * rdf32(0x8c013730u);
            }
        }
        /* 8c01366e  mov #8,r0 */
        /* 8c013670  fldi0 fr2 */
        fr2 = 0.0f;
        /* 8c013672  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x8u);
        /* 8c013674  mov #8,r0 */
        r0 = 0x8u;
        /* 8c013676  fmul fr4,fr3 */
        fr3 = fr3 * fr4;
        /* 8c013678  fcmp/gt fr3,fr2 */
        t = fr2 > fr3;
        /* 8c01367a  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c01367c  mova @(0x8c013734),r0 */
        r0 = 0x8c013734u;
        /* 8c01367e  bf/s 0x8c01368e; 8c013680  fmov.s @r0,fr5 */
        fr5 = rdf32(r0);
        if (t) {
            /* 8c013682  fneg fr4 */
            fr4 = -fr4;
            /* 8c013684  fmov fr4,fr3 */
            /* 8c013686  fabs fr3 */
            /* 8c013688  fadd fr5,fr3 */
            fr3 = f_abs(fr4) + fr5;
            /* 8c01368a  bra 0x8c0136a6; 8c01368c  fmov.s fr3,@r15 */
            wrf32(r15, fr3);
        } else {
            /* 8c01368e  mov #8,r0 */
            /* 8c013690  fldi0 fr3 */
            /* 8c013692  fmov.s @(r0,r15),fr2 */
            /* 8c013694  fcmp/gt fr3,fr2 */
            /* 8c013696  bf 0x8c0136a6 */
            if (rdf32(r15 + 0x8u) > (0.0f)) {
                /* 8c013698  mova @(0x8c013738),r0 */
                /* 8c01369a  fmov fr4,fr1 */
                /* 8c01369c  fmov.s @r0,fr0 */
                /* 8c01369e  fabs fr1 */
                /* 8c0136a0  fneg fr1 */
                /* 8c0136a2  fadd fr0,fr1 */
                fr1 = (-f_abs(fr4)) + rdf32(0x8c013738u);
                /* 8c0136a4  fmov.s fr1,@r15 */
                wrf32(r15, fr1);
            }
        }
        /* 8c0136a6  fmov.s @r15,fr2 */
        fr2 = rdf32(r15);
        /* 8c0136a8  fldi1 fr3 */
        fr3 = 1.0f;
        /* 8c0136aa  fcmp/gt fr3,fr2 */
        /* 8c0136ac  bf 0x8c0136b0 */
        if (fr2 > fr3) {
            /* 8c0136ae  fmov.s fr3,@r15 */
            wrf32(r15, fr3);
        }
        /* 8c0136b0  fmov.s @r15,fr2 */
        fr2 = rdf32(r15);
        /* 8c0136b2  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c0136b4  fcmp/gt fr2,fr3 */
        /* 8c0136b6  bf 0x8c0136ba */
        if (fr3 > fr2) {
            /* 8c0136b8  fmov.s fr3,@r15 */
            wrf32(r15, fr3);
        }
        /* 8c0136ba  mova @(0x8c01373c),r0 */
        /* 8c0136bc  fmov.s @r0,fr6 */
        fr6 = rdf32(0x8c01373cu);
        /* 8c0136be  fcmp/gt fr6,fr4 */
        /* 8c0136c0  bf 0x8c0136de */
        if (fr4 > fr6) {
            /* 8c0136c2  mov #4,r0 */
            /* 8c0136c4  fldi1 fr2 */
            fr2 = 1.0f;
            /* 8c0136c6  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x4u);
            /* 8c0136c8  fmov.s @r15,fr1 */
            fr1 = rdf32(r15);
            /* 8c0136ca  fabs fr3 */
            /* 8c0136cc  fneg fr3 */
            /* 8c0136ce  fadd fr2,fr3 */
            fr3 = (-f_abs(fr3)) + fr2;
            /* 8c0136d0  mov.w @(0x8c013728),r0 */
            r0 = 0x1464u;
            /* 8c0136d2  fmov fr6,fr0 */
            /* 8c0136d4  fmul fr3,fr1 */
            /* 8c0136d6  fmov.s @(r0,r13),fr3 */
            /* 8c0136d8  fmac fr0,fr1,fr3 */
            fr3 = sh4_fmac(fr6, (fr1 * fr3), rdf32(r13 + 0x1464u));
            /* 8c0136da  bra 0x8c0136fc; 8c0136dc  fmov.s fr3,@(r0,r13) */
            wrf32(r0 + r13, fr3);
        } else {
            /* 8c0136de  fcmp/gt fr4,fr5 */
            /* 8c0136e0  bf 0x8c0136fc */
            if (fr5 > fr4) {
                /* 8c0136e2  mov #4,r0 */
                /* 8c0136e4  fldi1 fr2 */
                fr2 = 1.0f;
                /* 8c0136e6  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x4u);
                /* 8c0136e8  fmov.s @r15,fr1 */
                fr1 = rdf32(r15);
                /* 8c0136ea  fabs fr3 */
                /* 8c0136ec  fneg fr3 */
                /* 8c0136ee  fadd fr2,fr3 */
                fr3 = (-f_abs(fr3)) + fr2;
                /* 8c0136f0  mov.w @(0x8c01372a),r0 */
                r0 = 0x1468u;
                /* 8c0136f2  fmov fr6,fr0 */
                /* 8c0136f4  fmul fr3,fr1 */
                /* 8c0136f6  fmov.s @(r0,r13),fr3 */
                /* 8c0136f8  fmac fr0,fr1,fr3 */
                fr3 = sh4_fmac(fr6, (fr1 * fr3), rdf32(r13 + 0x1468u));
                /* 8c0136fa  fmov.s fr3,@(r0,r13) */
                wrf32(r0 + r13, fr3);
            }
        }
        /* 8c0136fc  mov.w @(0x8c01372c),r0 */
        r0 = 0x146cu;
        /* 8c0136fe  fldi1 fr3 */
        fr3 = 1.0f;
        /* 8c013700  fmov.s @(r0,r13),fr2 */
        /* 8c013702  fcmp/gt fr3,fr2 */
        /* 8c013704  bf 0x8c013708 */
        if (rdf32(r13 + 0x146cu) > fr3) {
            /* 8c013706  fmov.s fr3,@(r0,r13) */
            wrf32(r0 + r13, fr3);
        }
        /* 8c013708  mov.w @(0x8c01372e),r0 */
        r0 = 0x1470u;
        /* 8c01370a  fldi1 fr3 */
        fr3 = 1.0f;
        /* 8c01370c  fmov.s @(r0,r13),fr2 */
        /* 8c01370e  fcmp/gt fr3,fr2 */
        /* 8c013710  bf 0x8c013714 */
        if (rdf32(r13 + 0x1470u) > fr3) {
            /* 8c013712  fmov.s fr3,@(r0,r13) */
            wrf32(r0 + r13, fr3);
        }
    }
    /* 8c013714  add #60,r15 */
    r15 += 60u;
    /* 8c013716  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c013718  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c01371a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c01371c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c01371e  rts; 8c013720  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
