#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c01ac9a(u32 param_1, u32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c01ac9a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c01ac9c  add #-32,r15 */
    r15 -= 32u;
    /* 8c01ac9e  mov #28,r0 */
    r0 = 0x1cu;
    /* 8c01aca0  mov.l r4,@(20,r15) */
    wr32(r15 + 20u, r4);
    /* 8c01aca2  mov.l r5,@(16,r15) */
    wr32(r15 + 16u, param_2);
    /* 8c01aca4  mov.l @(20,r15),r3 */
    /* 8c01aca6  fmov.s @r3,fr3 */
    fr3 = rdf32(rd32(r15 + 20u));
    /* 8c01aca8  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c01acaa  mov #24,r0 */
    r0 = 0x18u;
    /* 8c01acac  mov.l @(16,r15),r3 */
    /* 8c01acae  fmov.s @r3,fr3 */
    fr3 = rdf32(rd32(r15 + 16u));
    /* 8c01acb0  mov r15,r3 */
    /* 8c01acb2  add #24,r3 */
    r3 = r15 + 24u;
    /* 8c01acb4  mov r3,r4 */
    /* 8c01acb6  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c01acb8  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c01acba  mov #4,r0 */
    r0 = 0x4u;
    /* 8c01acbc  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c01acbe  fmov.s @r4+,fr5 */
    fr5 = rdf32(r3);
    r4 = r3 + 4u;
    /* 8c01acc0  fmul fr5,fr5 */
    fr5 = fr5 * fr5;
    /* 8c01acc2  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c01acc4  fmov fr4,fr0 */
    /* 8c01acc6  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr4, fr4, fr5);
    /* 8c01acc8  fmov fr5,fr4 */
    /* 8c01acca  fsqrt fr4 */
    fr4 = sh4_fsqrt_rm(fr5);
    /* 8c01accc  fmov fr4,fr2 */
    /* 8c01acce  fcmp/gt fr2,fr3 */
    t = fr3 > fr4;
    /* 8c01acd0  bf/s 0x8c01ad32; 8c01acd2  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    if (t) {
        /* 8c01acd4  mov r15,r2 */
        /* 8c01acd6  add #24,r2 */
        r2 = r15 + 24u;
        /* 8c01acd8  mov r2,r4 */
        /* 8c01acda  mov.l @(0x8c01adb4),r3 */
        /* 8c01acdc  mov.l r2,@r15 */
        wr32(r15, r2);
        /* 8c01acde  fmov.s @r4+,fr4 */
        fr4 = rdf32(r2);
        r4 = r2 + 4u;
        /* 8c01ace0  jsr @r3; 8c01ace2  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        r0 = tc_call(0x8c067fe0u, &a);
        fr0 = u2f(r0);
        /* 8c01ace4  mova @(0x8c01adb8),r0 */
        /* 8c01ace6  mov r15,r2 */
        /* 8c01ace8  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c01adb8u);
        /* 8c01acea  mov #4,r0 */
        /* 8c01acec  add #8,r2 */
        r2 = r15 + 8u;
        /* 8c01acee  fmul fr3,fr0 */
        /* 8c01acf0  ftrc fr0,fpul */
        fpul = (u32)sh4_ftrc((fr0 * fr3));
        /* 8c01acf2  sts fpul,r3 */
        /* 8c01acf4  mov.l r3,@r15 */
        wr32(r15, fpul);
        /* 8c01acf6  mov r15,r3 */
        /* 8c01acf8  fmov.s @(r0,r15),fr5 */
        fr5 = rdf32(r15 + 0x4u);
        /* 8c01acfa  mova @(0x8c01adbc),r0 */
        /* 8c01acfc  mov.l @r15,r1 */
        r1 = rd32(r15);
        /* 8c01acfe  add #12,r3 */
        r3 = r15 + 12u;
        /* 8c01ad00  fmov fr5,fr3 */
        /* 8c01ad02  fmul fr5,fr3 */
        fr3 = fr5 * fr5;
        /* 8c01ad04  fmov.s @r0,fr0 */
        fr0 = rdf32(0x8c01adbcu);
        /* 8c01ad06  mova @(0x8c01adc0),r0 */
        /* 8c01ad08  fmov fr5,fr2 */
        fr2 = fr5;
        /* 8c01ad0a  lds r1,fpul */
        fpul = r1;
        /* 8c01ad0c  fmul fr5,fr3 */
        /* 8c01ad0e  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(fr0, (fr3 * fr5), fr2);
        /* 8c01ad10  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c01adc0u);
        /* 8c01ad12  fsca fpul,dr0 */
        sh4_fsca(fpul, &fr0, &fr1);
        /* 8c01ad14  mov #12,r0 */
        /* 8c01ad16  fmov fr2,fr4 */
        /* 8c01ad18  fmul fr3,fr4 */
        fr4 = fr2 * fr3;
        /* 8c01ad1a  fmov.s fr0,@r2 */
        wrf32(r2, fr0);
        /* 8c01ad1c  fmov.s fr1,@r3 */
        wrf32(r3, fr1);
        /* 8c01ad1e  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0xcu);
        /* 8c01ad20  mov.l @(20,r15),r3 */
        r3 = rd32(r15 + 20u);
        /* 8c01ad22  fmov fr4,fr1 */
        /* 8c01ad24  mov #8,r0 */
        /* 8c01ad26  fmul fr2,fr1 */
        fr1 = fr4 * fr2;
        /* 8c01ad28  fmov.s fr1,@r3 */
        wrf32(r3, fr1);
        /* 8c01ad2a  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x8u);
        /* 8c01ad2c  mov.l @(16,r15),r3 */
        r3 = rd32(r15 + 16u);
        /* 8c01ad2e  fmul fr2,fr4 */
        fr4 = fr4 * fr2;
        /* 8c01ad30  fmov.s fr4,@r3 */
        wrf32(r3, fr4);
    }
    /* 8c01ad32  add #32,r15 */
    r15 += 32u;
    /* 8c01ad34  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c01ad36  rts; 8c01ad38  nop */
    return;
}
