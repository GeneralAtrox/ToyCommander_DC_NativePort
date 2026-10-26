#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c0624fa(u32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r0 = 0, r3 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c0624fa  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0624fc  mov #16,r0 */
    /* 8c0624fe  mov r4,r13 */
    r13 = param_1;
    /* 8c062500  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c062502  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c062504  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c062506  mov r5,r10 */
    r10 = param_2;
    /* 8c062508  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c06250a  mov r6,r9 */
    r9 = param_3;
    /* 8c06250c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06250e  fmov.s @(r0,r13),fr4 */
    fr4 = rdf32(param_1 + 0x10u);
    /* 8c062510  mov #12,r0 */
    /* 8c062512  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(param_1 + 0xcu);
    /* 8c062514  mova @(0x8c062594),r0 */
    /* 8c062516  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c062518  fmov fr5,fr3 */
    /* 8c06251a  fmul fr5,fr3 */
    fr3 = fr5 * fr5;
    /* 8c06251c  fmov.s @r0,fr2 */
    fr2 = rdf32(0x8c062594u);
    /* 8c06251e  mov.l @(0x8c062590),r12 */
    r12 = 0x8c067fe0u;
    /* 8c062520  fmac fr0,fr4,fr3 */
    fr3 = sh4_fmac(fr0, fr4, fr3);
    /* 8c062522  fsqrt fr3 */
    fr3 = sh4_fsqrt_rm(fr3);
    /* 8c062524  fmov fr3,fr4 */
    fr4 = fr3;
    /* 8c062526  fcmp/gt fr2,fr4 */
    t = fr4 > fr2;
    /* 8c062528  bf/s 0x8c06259c; 8c06252a  mov r7,r11 */
    r11 = param_4;
    if (!t) {
        /* 8c06259c  tst r10,r10 */
        /* 8c06259e  bt 0x8c0625b4 */
        if (r10 != 0) {
            /* 8c0625a0  mov #20,r0 */
            /* 8c0625a2  fmov.s @(r0,r13),fr5 */
            fr5 = rdf32(r13 + 0x14u);
            /* 8c0625a4  jsr @r12; 8c0625a6  fneg fr5 */
            fr5 = -fr5;
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = param_1;
            a.r[1] = param_2;
            a.r[2] = param_3;
            a.r[3] = param_4;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            r0 = tc_call(r12, &a);
            fr0 = u2f(r0);
            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c0625a8  mova @(0x8c06292c),r0 */
            /* 8c0625aa  fmov.s @r0,fr3 */
            /* 8c0625ac  fmul fr3,fr0 */
            /* 8c0625ae  ftrc fr0,fpul */
            fpul = (u32)sh4_ftrc((fr0 * rdf32(0x8c06292cu)));
            /* 8c0625b0  sts fpul,r3 */
            /* 8c0625b2  mov.l r3,@r10 */
            wr32(r10, fpul);
        }
        /* 8c0625b4  tst r9,r9 */
        /* 8c0625b6  bt 0x8c0625cc */
        if (r9 != 0) {
            /* 8c0625b8  mov #4,r0 */
            /* 8c0625ba  fmov.s @(r0,r13),fr5 */
            fr5 = rdf32(r13 + 0x4u);
            /* 8c0625bc  jsr @r12; 8c0625be  fmov.s @r13,fr4 */
            fr4 = rdf32(r13);
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = param_1;
            a.r[1] = param_2;
            a.r[2] = param_3;
            a.r[3] = param_4;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            r0 = tc_call(r12, &a);
            fr0 = u2f(r0);
            r9 = sh4_r(9); r11 = sh4_r(11); r13 = sh4_r(13);
            /* 8c0625c0  mova @(0x8c06292c),r0 */
            /* 8c0625c2  fmov.s @r0,fr3 */
            /* 8c0625c4  fmul fr3,fr0 */
            /* 8c0625c6  ftrc fr0,fpul */
            fpul = (u32)sh4_ftrc((fr0 * rdf32(0x8c06292cu)));
            /* 8c0625c8  sts fpul,r3 */
            /* 8c0625ca  mov.l r3,@r9 */
            wr32(r9, fpul);
        }
        /* 8c0625cc  tst r11,r11 */
        /* 8c0625ce  bt 0x8c0625d4 */
        if (r11 != 0) {
            /* 8c0625d0  mov #0,r1 */
            /* 8c0625d2  mov.l r1,@r11 */
            wr32(r11, 0x0u);
        }
    } else {
        /* 8c06252c  tst r10,r10 */
        /* 8c06252e  bt 0x8c062544 */
        if (r10 != 0) {
            /* 8c062530  mov #20,r0 */
            /* 8c062532  fmov.s @(r0,r13),fr5 */
            fr5 = rdf32(r13 + 0x14u);
            /* 8c062534  jsr @r12; 8c062536  fneg fr5 */
            fr5 = -fr5;
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = param_1;
            a.r[1] = param_2;
            a.r[2] = param_3;
            a.r[3] = param_4;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            r0 = tc_call(r12, &a);
            fr0 = u2f(r0);
            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c062538  mova @(0x8c062598),r0 */
            /* 8c06253a  fmov.s @r0,fr3 */
            /* 8c06253c  fmul fr3,fr0 */
            /* 8c06253e  ftrc fr0,fpul */
            fpul = (u32)sh4_ftrc((fr0 * rdf32(0x8c062598u)));
            /* 8c062540  sts fpul,r3 */
            /* 8c062542  mov.l r3,@r10 */
            wr32(r10, fpul);
        }
        /* 8c062544  tst r9,r9 */
        /* 8c062546  bt 0x8c06255e */
        if (r9 != 0) {
            /* 8c062548  mov #8,r0 */
            /* 8c06254a  fmov.s @(r0,r13),fr5 */
            fr5 = rdf32(r13 + 0x8u);
            /* 8c06254c  mov #32,r0 */
            r0 = 0x20u;
            /* 8c06254e  jsr @r12; 8c062550  fmov.s @(r0,r13),fr4 */
            fr4 = rdf32(r0 + r13);
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = param_1;
            a.r[1] = param_2;
            a.r[2] = param_3;
            a.r[3] = param_4;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            r0 = tc_call(r12, &a);
            fr0 = u2f(r0);
            r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c062552  mova @(0x8c062598),r0 */
            /* 8c062554  fmov.s @r0,fr3 */
            /* 8c062556  fmul fr3,fr0 */
            /* 8c062558  ftrc fr0,fpul */
            fpul = (u32)sh4_ftrc((fr0 * rdf32(0x8c062598u)));
            /* 8c06255a  sts fpul,r3 */
            /* 8c06255c  mov.l r3,@r9 */
            wr32(r9, fpul);
        }
        /* 8c06255e  tst r11,r11 */
        /* 8c062560  bt 0x8c0625d4 */
        if (r11 != 0) {
            /* 8c062562  mov #12,r0 */
            /* 8c062564  fmov.s @(r0,r13),fr5 */
            fr5 = rdf32(r13 + 0xcu);
            /* 8c062566  mov #16,r0 */
            r0 = 0x10u;
            /* 8c062568  jsr @r12; 8c06256a  fmov.s @(r0,r13),fr4 */
            fr4 = rdf32(r0 + r13);
            sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = param_1;
            a.r[1] = param_2;
            a.r[2] = param_3;
            a.r[3] = param_4;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            r0 = tc_call(r12, &a);
            fr0 = u2f(r0);
            r11 = sh4_r(11); r13 = sh4_r(13);
            /* 8c06256c  mova @(0x8c062598),r0 */
            /* 8c06256e  fmov.s @r0,fr3 */
            /* 8c062570  fmul fr3,fr0 */
            /* 8c062572  ftrc fr0,fpul */
            fpul = (u32)sh4_ftrc((fr0 * rdf32(0x8c062598u)));
            /* 8c062574  sts fpul,r3 */
            r3 = fpul;
            /* 8c062576  bra 0x8c0625d4; 8c062578  mov.l r3,@r11 */
            wr32(r11, r3);
        }
    }
    /* 8c0625d4  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0625d6  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c0625d8  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c0625da  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c0625dc  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0625de  rts; 8c0625e0  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
