#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c05ffb4(u32 param_1)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c05ffb4  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c05ffb6  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c05ffb8  add #-16,r15 */
    r15 -= 16u;
    /* 8c05ffba  mov r4,r13 */
    r13 = r4;
    /* 8c05ffbc  add #16,r4 */
    r4 += 16u;
    /* 8c05ffbe  mov r4,r6 */
    r6 = r4;
    /* 8c05ffc0  add #12,r4 */
    r4 += 12u;
    /* 8c05ffc2  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c05ffc4  mov r15,r7 */
    /* 8c05ffc6  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c05ffc8  add #4,r7 */
    r7 = r15 + 4u;
    /* 8c05ffca  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c05ffcc  mov r7,r5 */
    /* 8c05ffce  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c05ffd0  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c05ffd2  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c05ffd4  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c05ffd6  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c05ffd8  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c05ffda  mov.l @(0x8c0600a0),r2 */
    /* 8c05ffdc  mov r15,r4 */
    r4 = r15;
    /* 8c05ffde  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c05ffe0  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c05ffe2  fmov.s fr9,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr9);
    /* 8c05ffe4  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c05ffe6  jsr @r2; 8c05ffe8  add #4,r4 */
    r4 += 4u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    r5 = sh4_r(5); r6 = sh4_r(6); r7 = sh4_r(7); r13 = sh4_r(13);
    /* 8c05ffea  mov r13,r4 */
    /* 8c05ffec  add #40,r4 */
    r4 = r13 + 40u;
    /* 8c05ffee  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c05fff0  mov #4,r0 */
    /* 8c05fff2  fmov fr0,fr10 */
    fr10 = fr0;
    /* 8c05fff4  fmov fr4,fr11 */
    /* 8c05fff6  fmul fr4,fr11 */
    fr11 = fr4 * fr4;
    /* 8c05fff8  fmov.s @(r0,r4),fr4 */
    fr4 = rdf32(r4 + 0x4u);
    /* 8c05fffa  mova @(0x8c0600a4),r0 */
    /* 8c05fffc  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c0600a4u);
    /* 8c05fffe  fmov fr4,fr5 */
    /* 8c060000  fmul fr4,fr5 */
    fr5 = fr4 * fr4;
    /* 8c060002  fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c060004  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c060006  fsub fr11,fr5 */
    /* 8c060008  fdiv fr10,fr5 */
    /* 8c06000a  fadd fr4,fr5 */
    /* 8c06000c  fmul fr3,fr5 */
    fr5 = (((fr5 - fr11) / fr10) + fr4) * fr3;
    /* 8c06000e  fmov fr5,fr1 */
    fr1 = fr5;
    /* 8c060010  fcmp/gt fr2,fr1 */
    t = fr1 > fr2;
    /* 8c060012  bt/s 0x8c06002c; 8c060014  fmov.s fr5,@r15 */
    wrf32(r15, fr5);
    if (!t) {
        /* 8c060016  mov.l @(16,r13),r2 */
        r2 = rd32(r13 + 16u);
        /* 8c060018  mov #40,r0 */
        /* 8c06001a  mov.l @(20,r13),r3 */
        r3 = rd32(r13 + 20u);
        /* 8c06001c  mov.l r2,@r13 */
        wr32(r13, r2);
        /* 8c06001e  mov.l r3,@(4,r13) */
        wr32(r13 + 4u, r3);
        /* 8c060020  mov.l @(24,r13),r2 */
        /* 8c060022  mov.l r2,@(8,r13) */
        wr32(r13 + 8u, rd32(r13 + 24u));
        /* 8c060024  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x28u);
        /* 8c060026  mov #12,r0 */
        r0 = 0xcu;
        /* 8c060028  bra 0x8c060096; 8c06002a  fmov.s fr3,@(r0,r13) */
        wrf32(r0 + r13, fr3);
    } else {
        /* 8c06002c  fcmp/gt fr1,fr4 */
        /* 8c06002e  bt 0x8c060042 */
        if (!(fr4 > fr1)) {
            /* 8c060030  mov.l @(28,r13),r3 */
            r3 = rd32(r13 + 28u);
            /* 8c060032  mov #44,r0 */
            r0 = 0x2cu;
            /* 8c060034  mov.l @(32,r13),r2 */
            r2 = rd32(r13 + 32u);
            /* 8c060036  mov.l r3,@r13 */
            wr32(r13, r3);
            /* 8c060038  mov.l r2,@(4,r13) */
            wr32(r13 + 4u, r2);
            /* 8c06003a  mov.l @(36,r13),r3 */
            /* 8c06003c  mov.l r3,@(8,r13) */
            wr32(r13 + 8u, rd32(r13 + 36u));
            /* 8c06003e  bra 0x8c060092; 8c060040  fmov.s @(r0,r13),fr3 */
            fr3 = rdf32(r0 + r13);
        } else {
            /* 8c060042  mov r15,r4 */
            /* 8c060044  add #4,r4 */
            r4 = r15 + 4u;
            /* 8c060046  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c060048  mov r15,r6 */
            /* 8c06004a  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c06004c  add #4,r6 */
            r6 = r15 + 4u;
            /* 8c06004e  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c060050  mov r6,r5 */
            /* 8c060052  fmul fr3,fr5 */
            fr5 = fr5 * fr3;
            /* 8c060054  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c060056  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c060058  fmul fr3,fr6 */
            fr6 = fr6 * fr3;
            /* 8c06005a  mov r13,r4 */
            /* 8c06005c  add #16,r4 */
            r4 = r13 + 16u;
            /* 8c06005e  fmul fr3,fr4 */
            fr4 = fr4 * fr3;
            /* 8c060060  mov r13,r7 */
            r7 = r13;
            /* 8c060062  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c060064  fmov.s fr6,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr6);
            /* 8c060066  mov r13,r5 */
            /* 8c060068  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
            /* 8c06006a  mov r15,r6 */
            /* 8c06006c  add #4,r6 */
            r6 = r15 + 4u;
            /* 8c06006e  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c060070  fmov.s @r6+,fr7 */
            fr7 = rdf32(r6);
            r6 += 4u;
            /* 8c060072  add #8,r5 */
            r5 = r13 + 8u;
            /* 8c060074  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c060076  fmov.s @r6+,fr6 */
            fr6 = rdf32(r6);
            r6 += 4u;
            /* 8c060078  fadd fr7,fr8 */
            fr8 = fr8 + fr7;
            /* 8c06007a  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c06007c  fmov.s @r6,fr4 */
            fr4 = rdf32(r6);
            /* 8c06007e  fadd fr6,fr9 */
            fr9 = fr9 + fr6;
            /* 8c060080  fadd fr4,fr5 */
            fr5 = fr5 + fr4;
            /* 8c060082  fmov.s fr5,@r5 */
            wrf32(r5, fr5);
            /* 8c060084  fmov.s fr9,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr9);
            /* 8c060086  fmov.s fr8,@r7 */
            wrf32(r7, fr8);
            /* 8c060088  fmov.s @r15,fr0 */
            fr0 = rdf32(r15);
            /* 8c06008a  fmul fr0,fr10 */
            /* 8c06008c  fmac fr0,fr10,fr11 */
            fr11 = sh4_fmac(fr0, (fr10 * fr0), fr11);
            /* 8c06008e  fmov fr11,fr3 */
            /* 8c060090  fsqrt fr3 */
            fr3 = sh4_fsqrt_rm(fr11);
        }
        /* 8c060092  mov #12,r0 */
        r0 = 0xcu;
        /* 8c060094  fmov.s fr3,@(r0,r13) */
        wrf32(r0 + r13, fr3);
    }
    /* 8c060096  add #16,r15 */
    r15 += 16u;
    /* 8c060098  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c06009a  rts; 8c06009c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(7, r7); sh4_set_r(13, r13);
    return;
}
