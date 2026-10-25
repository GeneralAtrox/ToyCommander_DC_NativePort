#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c02c670(u32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    fr7 = param_fr7;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c02c670  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c02c672  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c02c674  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c02c676  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c02c678  add #-36,r15 */
    r15 -= 36u;
    /* 8c02c67a  fcmp/gt fr5,fr4 */
    t = fr4 > fr5;
    /* 8c02c67c  mov #8,r0 */
    r0 = 0x8u;
    /* 8c02c67e  fmov.s fr6,@(r0,r15) */
    wrf32(r0 + r15, fr6);
    /* 8c02c680  mov #20,r0 */
    r0 = 0x14u;
    /* 8c02c682  mov.l r4,@(28,r15) */
    wr32(r15 + 28u, r4);
    /* 8c02c684  mov r5,r12 */
    r12 = r5;
    /* 8c02c686  fmov.s fr7,@(r0,r15) */
    wrf32(r0 + r15, fr7);
    /* 8c02c688  bf/s 0x8c02c690; 8c02c68a  mov.l r6,@(32,r15) */
    wr32(r15 + 32u, r6);
    if (t) {
        /* 8c02c68c  bra 0x8c02c692; 8c02c68e  fmov fr4,fr3 */
        fr3 = fr4;
    } else {
        /* 8c02c690  fmov fr5,fr3 */
        fr3 = fr5;
    }
    /* 8c02c692  fcmp/gt fr4,fr5 */
    t = fr5 > fr4;
    /* 8c02c694  mov #12,r0 */
    r0 = 0xcu;
    /* 8c02c696  bf/s 0x8c02c69e; 8c02c698  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    if (t) {
        /* 8c02c69a  bra 0x8c02c6a0; 8c02c69c  fmov fr4,fr2 */
        fr2 = fr4;
    } else {
        /* 8c02c69e  fmov fr5,fr2 */
        fr2 = fr5;
    }
    /* 8c02c6a0  mova @(0x8c02c818),r0 */
    /* 8c02c6a2  mov.l @(0x8c02c814),r13 */
    r13 = 0x8c068140u;
    /* 8c02c6a4  fmov.s fr2,@r15 */
    wrf32(r15, fr2);
    /* 8c02c6a6  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c02c818u);
    /* 8c02c6a8  mova @(0x8c02c81c),r0 */
    /* 8c02c6aa  fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c02c81cu);
    /* 8c02c6ac  mov #20,r0 */
    /* 8c02c6ae  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x14u);
    /* 8c02c6b0  jsr @r13; 8c02c6b2  fmac fr0,fr3,fr4 */
    fr4 = sh4_fmac(fr0, fr3, fr4);
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.fr[4] = 0;
    r0 = tc_call(0x8c068140u, &a);
    fr0 = u2f(r0);
    /* 8c02c6b4  mov #4,r0 */
    r0 = 0x4u;
    /* 8c02c6b6  mov.l @(0x8c02c820),r11 */
    r11 = 0x8c0cd33cu;
    /* 8c02c6b8  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c02c6ba  mova @(0x8c02c824),r0 */
    /* 8c02c6bc  fmov.s @r0,fr8 */
    fr8 = rdf32(0x8c02c824u);
    /* 8c02c6be  mov #8,r0 */
    /* 8c02c6c0  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c02c6c2  mov #16,r0 */
    r0 = 0x10u;
    /* 8c02c6c4  mov.l @(0x8c02c828),r3 */
    /* 8c02c6c6  mov #0,r7 */
    /* 8c02c6c8  fadd fr0,fr3 */
    fr3 = fr3 + fr0;
    /* 8c02c6ca  mov #-1,r6 */
    /* 8c02c6cc  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c02c6ce  mov #4,r0 */
    /* 8c02c6d0  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c02c6d2  mov #12,r0 */
    /* 8c02c6d4  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0xcu);
    /* 8c02c6d6  mov #8,r0 */
    /* 8c02c6d8  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x8u);
    /* 8c02c6da  mov #12,r0 */
    /* 8c02c6dc  fsub fr2,fr6 */
    fr6 = fr6 - fr2;
    /* 8c02c6de  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0xcu);
    /* 8c02c6e0  mov.l @(16,r11),r5 */
    r5 = rd32(0x8c0cd34cu);
    /* 8c02c6e2  fmov fr3,fr7 */
    fr7 = fr3;
    /* 8c02c6e4  jsr @r3; 8c02c6e6  mov r11,r4 */
    r4 = r11;
    sh4_set_r(11, r11);
    a.r[0] = 0x8c0cd33cu;
    a.r[1] = r5;
    a.r[2] = 0xffffffffu;
    a.r[3] = 0x0u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    r0 = tc_call(0x8c029308u, &a);
    r11 = sh4_r(11);
    /* 8c02c6e8  mova @(0x8c02c824),r0 */
    /* 8c02c6ea  fmov.s @r15,fr6 */
    fr6 = rdf32(r15);
    /* 8c02c6ec  fmov.s @r0,fr8 */
    fr8 = rdf32(0x8c02c824u);
    /* 8c02c6ee  mov #16,r0 */
    /* 8c02c6f0  fmov.s @(r0,r15),fr7 */
    fr7 = rdf32(r15 + 0x10u);
    /* 8c02c6f2  mov #4,r0 */
    /* 8c02c6f4  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c02c6f6  mov #8,r0 */
    /* 8c02c6f8  fmov.s @r15,fr4 */
    fr4 = rdf32(r15);
    /* 8c02c6fa  mov #0,r7 */
    r7 = 0x0u;
    /* 8c02c6fc  fadd fr3,fr6 */
    fr6 = fr6 + fr3;
    /* 8c02c6fe  mov.l @(16,r11),r5 */
    r5 = rd32(r11 + 16u);
    /* 8c02c700  mov.l @(0x8c02c828),r3 */
    /* 8c02c702  mov #-1,r6 */
    r6 = 0xffffffffu;
    /* 8c02c704  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x8u);
    /* 8c02c706  jsr @r3; 8c02c708  mov r11,r4 */
    r4 = r11;
    a.r[0] = r11;
    a.r[1] = r5;
    a.r[2] = 0xffffffffu;
    a.r[3] = 0x0u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    r0 = tc_call(0x8c029308u, &a);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c02c70a  mov #4,r0 */
    /* 8c02c70c  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c02c70e  mov #12,r0 */
    /* 8c02c710  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0xcu);
    /* 8c02c712  mov #12,r0 */
    r0 = 0xcu;
    /* 8c02c714  tst r12,r12 */
    t = r12 == 0;
    /* 8c02c716  fsub fr3,fr2 */
    fr2 = fr2 - fr3;
    /* 8c02c718  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c02c71a  fmov.s @r15,fr1 */
    /* 8c02c71c  fadd fr3,fr1 */
    fr1 = rdf32(r15) + fr3;
    /* 8c02c71e  bt/s 0x8c02c804; 8c02c720  fmov.s fr1,@r15 */
    wrf32(r15, fr1);
    if (!t) {
        /* 8c02c722  mova @(0x8c02c818),r0 */
        /* 8c02c724  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c02c818u);
        /* 8c02c726  mova @(0x8c02c82c),r0 */
        /* 8c02c728  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c02c82cu);
        /* 8c02c72a  mov #20,r0 */
        /* 8c02c72c  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x14u);
        /* 8c02c72e  jsr @r13; 8c02c730  fmac fr0,fr3,fr4 */
        fr4 = sh4_fmac(fr0, fr3, fr4);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        r0 = tc_call(r13, &a);
        fr0 = u2f(r0);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c02c732  mov.l @(28,r15),r3 */
        r3 = rd32(r15 + 28u);
        /* 8c02c734  mov #12,r0 */
        /* 8c02c736  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0xcu);
        /* 8c02c738  mov #24,r0 */
        r0 = 0x18u;
        /* 8c02c73a  mov.l @r3,r2 */
        r2 = rd32(r3);
        /* 8c02c73c  fmov.s @r15,fr3 */
        fr3 = rdf32(r15);
        /* 8c02c73e  lds r2,fpul */
        /* 8c02c740  fsub fr3,fr2 */
        /* 8c02c742  fmov fr0,fr4 */
        /* 8c02c744  float fpul,fr1 */
        /* 8c02c746  lds r12,fpul */
        /* 8c02c748  fsub fr4,fr2 */
        /* 8c02c74a  float fpul,fr0 */
        /* 8c02c74c  fmul fr1,fr2 */
        /* 8c02c74e  fmov fr2,fr4 */
        /* 8c02c750  fdiv fr0,fr4 */
        /* 8c02c752  fadd fr3,fr4 */
        /* 8c02c754  fldi1 fr3 */
        /* 8c02c756  fneg fr3 */
        /* 8c02c758  fadd fr3,fr4 */
        fr4 = ((((((fr2 - fr3) - fr0) * ((f32)(s32)r2))) / ((f32)(s32)r12)) + fr3) + (-(1.0f));
        /* 8c02c75a  fmov.s fr4,@(r0,r15) */
        wrf32(r0 + r15, fr4);
        /* 8c02c75c  mov #4,r0 */
        /* 8c02c75e  fmov.s @(r0,r15),fr3 */
        /* 8c02c760  mova @(0x8c02c818),r0 */
        /* 8c02c762  fmov fr4,fr6 */
        /* 8c02c764  fadd fr3,fr6 */
        fr6 = fr4 + rdf32(r15 + 0x4u);
        /* 8c02c766  fmov.s fr6,@-r15 */
        r15 -= 4u;
        wrf32(r15, fr6);
        /* 8c02c768  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c02c818u);
        /* 8c02c76a  mova @(0x8c02c830),r0 */
        /* 8c02c76c  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c02c830u);
        /* 8c02c76e  mov #24,r0 */
        /* 8c02c770  fmov.s @(r0,r15),fr0 */
        fr0 = rdf32(r15 + 0x18u);
        /* 8c02c772  jsr @r13; 8c02c774  fmac fr0,fr2,fr4 */
        fr4 = sh4_fmac(fr0, fr2, fr4);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        r0 = tc_call(r13, &a);
        fr0 = u2f(r0);
        /* 8c02c776  mov #28,r0 */
        /* 8c02c778  mov.l @(0x8c02c834),r3 */
        /* 8c02c77a  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0x1cu);
        /* 8c02c77c  mov #12,r0 */
        /* 8c02c77e  fmov.s @(r0,r15),fr5 */
        fr5 = rdf32(r15 + 0xcu);
        /* 8c02c780  mov #16,r0 */
        /* 8c02c782  fmov.s @r15+,fr6 */
        fr6 = rdf32(r15);
        r15 += 4u;
        /* 8c02c784  fsub fr0,fr4 */
        fr4 = fr4 - fr0;
        /* 8c02c786  mov.l @r3,r5 */
        r5 = rd32(0x8c0cd360u);
        /* 8c02c788  mov #-1,r6 */
        r6 = 0xffffffffu;
        /* 8c02c78a  fmov.s @(r0,r15),fr7 */
        fr7 = rdf32(r15 + 0x10u);
        /* 8c02c78c  mova @(0x8c02c83c),r0 */
        /* 8c02c78e  mov.l @(0x8c02c828),r3 */
        /* 8c02c790  fmov.s @r0,fr8 */
        fr8 = rdf32(0x8c02c83cu);
        /* 8c02c792  mov.l @(0x8c02c838),r4 */
        r4 = 0x8c0cd350u;
        /* 8c02c794  jsr @r3; 8c02c796  mov #0,r7 */
        r7 = 0x0u;
        a.r[0] = 0x8c0cd350u;
        a.r[1] = r5;
        a.r[2] = 0xffffffffu;
        a.r[3] = 0x0u;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        r0 = tc_call(0x8c029308u, &a);
        /* 8c02c798  mov.l @(0x8c02c840),r2 */
        /* 8c02c79a  jsr @r2; 8c02c79c  nop */
        a.r[0] = 0;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        r0 = tc_call(0x8c02855eu, &a);
        r13 = sh4_r(13);
        /* 8c02c79e  mova @(0x8c02c844),r0 */
        /* 8c02c7a0  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c02c844u);
        /* 8c02c7a2  mov #16,r0 */
        /* 8c02c7a4  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0x10u);
        /* 8c02c7a6  jsr @r13; 8c02c7a8  fadd fr3,fr4 */
        fr4 = fr4 + fr3;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        r0 = tc_call(r13, &a);
        fr0 = u2f(r0);
        r13 = sh4_r(13);
        /* 8c02c7aa  mova @(0x8c02c818),r0 */
        /* 8c02c7ac  fmov.s fr0,@-r15 */
        r15 -= 4u;
        wrf32(r15, fr0);
        /* 8c02c7ae  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c02c818u);
        /* 8c02c7b0  mov #28,r0 */
        /* 8c02c7b2  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0x1cu);
        /* 8c02c7b4  jsr @r13; 8c02c7b6  fadd fr3,fr4 */
        fr4 = fr4 + fr3;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        r0 = tc_call(r13, &a);
        fr0 = u2f(r0);
        r13 = sh4_r(13);
        /* 8c02c7b8  mova @(0x8c02c848),r0 */
        /* 8c02c7ba  fmov.s fr0,@-r15 */
        r15 -= 4u;
        wrf32(r15, fr0);
        /* 8c02c7bc  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c02c848u);
        /* 8c02c7be  mov #16,r0 */
        /* 8c02c7c0  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0x10u);
        /* 8c02c7c2  jsr @r13; 8c02c7c4  fadd fr3,fr4 */
        fr4 = fr4 + fr3;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        r0 = tc_call(r13, &a);
        fr0 = u2f(r0);
        r13 = sh4_r(13);
        /* 8c02c7c6  mova @(0x8c02c818),r0 */
        /* 8c02c7c8  fmov.s fr0,@-r15 */
        r15 -= 4u;
        wrf32(r15, fr0);
        /* 8c02c7ca  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c02c818u);
        /* 8c02c7cc  mov #12,r0 */
        /* 8c02c7ce  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0xcu);
        /* 8c02c7d0  jsr @r13; 8c02c7d2  fadd fr3,fr4 */
        fr4 = fr4 + fr3;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        r0 = tc_call(r13, &a);
        fr0 = u2f(r0);
        /* 8c02c7d4  fmov.s @r15+,fr5 */
        fr5 = rdf32(r15);
        r15 += 4u;
        /* 8c02c7d6  mova @(0x8c02c83c),r0 */
        r0 = 0x8c02c83cu;
        /* 8c02c7d8  mov.l @(0x8c02c84c),r4 */
        /* 8c02c7da  fmov.s @r15+,fr6 */
        fr6 = rdf32(r15);
        r15 += 4u;
        /* 8c02c7dc  mov.l @(0x8c02c850),r3 */
        /* 8c02c7de  fmov.s @r15+,fr7 */
        fr7 = rdf32(r15);
        r15 += 4u;
        /* 8c02c7e0  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c02c7e2  jsr @r3; 8c02c7e4  fmov.s @r0,fr8 */
        fr8 = rdf32(r0);
        a.r[0] = 0xafff6600u;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        r0 = tc_call(0x8c0511a2u, &a);
        r12 = sh4_r(12);
        /* 8c02c7e6  mov.l @(0x8c02c854),r1 */
        /* 8c02c7e8  mov.l @(32,r15),r2 */
        /* 8c02c7ea  mov.l @r1,r3 */
        /* 8c02c7ec  cmp/eq r2,r3 */
        /* 8c02c7ee  bf 0x8c02c804 */
        if (rd32(0x8c0a5a78u) == rd32(r15 + 32u)) {
            /* 8c02c7f0  mov.l @(0x8c02c85c),r1 */
            /* 8c02c7f2  mov.l @(0x8c02c858),r0 */
            /* 8c02c7f4  mov.l @(0x8c02c860),r4 */
            /* 8c02c7f6  mov.l r12,@r0 */
            wr32(0x8c0d2220u, r12);
            /* 8c02c7f8  mov.l @(28,r15),r3 */
            /* 8c02c7fa  mov.l r3,@r1 */
            wr32(0x8c0d221cu, rd32(r15 + 28u));
            /* 8c02c7fc  mov.l @r4,r0 */
            /* 8c02c7fe  mov.w @(0x8c02c810),r3 */
            /* 8c02c800  or r3,r0 */
            /* 8c02c802  mov.l r0,@r4 */
            wr32(0x8c0a5a6cu, (rd32(0x8c0a5a6cu) | 0x2000u));
        }
    }
    /* 8c02c804  add #36,r15 */
    r15 += 36u;
    /* 8c02c806  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c02c808  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c02c80a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c02c80c  rts; 8c02c80e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
