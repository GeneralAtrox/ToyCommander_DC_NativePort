#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c0344a4(s32 param_2, s32 param_3, s32 param_4)
{
    u32 r0 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r6 = (u32)param_4;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r3; (void)r4; (void)r5; (void)r6; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c0344a4  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0344a6  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0344a8  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0344aa  add #-56,r15 */
    r15 -= 56u;
    /* 8c0344ac  tst r6,r6 */
    t = r6 == 0;
    /* 8c0344ae  bt/s 0x8c0344b6; 8c0344b0  mov r5,r13 */
    r13 = r5;
    if (t) {
        /* 8c0344b6  mov.w @(0x8c0345de),r0 */
        /* 8c0344b8  mov r13,r6 */
        /* 8c0344ba  mov.w @(0x8c0345e0),r3 */
        /* 8c0344bc  add #72,r6 */
        r6 = r13 + 72u;
        /* 8c0344be  mov.l @(r0,r4),r4 */
        r4 = rd32(r4 + 0x10cu);
        /* 8c0344c0  mov r6,r5 */
        /* 8c0344c2  mov.w @(0x8c0345e2),r0 */
        /* 8c0344c4  add #8,r5 */
        r5 = r6 + 8u;
        /* 8c0344c6  add r4,r3 */
        r3 = 0xd8u + r4;
        /* 8c0344c8  mov.l @(0x8c0345e4),r12 */
        r12 = 0x8c0612e4u;
        /* 8c0344ca  mov.l r3,@(12,r15) */
        wr32(r15 + 12u, r3);
        /* 8c0344cc  fmov.s @(r0,r4),fr3 */
        fr3 = rdf32(r4 + 0xe4u);
        /* 8c0344ce  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
        /* 8c0344d0  mov.l @(12,r15),r4 */
        r4 = rd32(r15 + 12u);
        /* 8c0344d2  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c0344d4  fmov.s @r4+,fr5 */
        fr5 = rdf32(r4);
        r4 += 4u;
        /* 8c0344d6  fmul fr3,fr6 */
        fr6 = fr6 * fr3;
        /* 8c0344d8  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c0344da  fmul fr3,fr5 */
        fr5 = fr5 * fr3;
        /* 8c0344dc  fmul fr3,fr4 */
        fr4 = fr4 * fr3;
        /* 8c0344de  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c0344e0  fmov.s fr5,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr5);
        /* 8c0344e2  mov r13,r5 */
        /* 8c0344e4  add #96,r5 */
        r5 = r13 + 96u;
        /* 8c0344e6  fldi0 fr4 */
        fr4 = 0.0f;
        /* 8c0344e8  mov r5,r4 */
        /* 8c0344ea  add #8,r4 */
        r4 = r5 + 8u;
        /* 8c0344ec  fmov.s fr6,@r6 */
        wrf32(r6, fr6);
        /* 8c0344ee  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c0344f0  fmov.s fr4,@r4 */
        wrf32(r4, fr4);
        /* 8c0344f2  fmov.s fr4,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr4);
        /* 8c0344f4  mov r13,r4 */
        r4 = r13;
        /* 8c0344f6  jsr @r12; 8c0344f8  add #84,r4 */
        r4 += 84u;
        sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        r0 = tc_call(0x8c0612e4u, &a);
        fr0 = u2f(r0);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c0344fa  fsqrt fr0 */
        fr0 = sh4_fsqrt_rm(fr0);
        /* 8c0344fc  fldi1 fr4 */
        fr4 = 1.0f;
        /* 8c0344fe  fadd fr4,fr4 */
        fr4 = fr4 + fr4;
        /* 8c034500  mov #4,r0 */
        r0 = 0x4u;
        /* 8c034502  fmov fr0,fr3 */
        fr3 = fr0;
        /* 8c034504  fcmp/gt fr4,fr3 */
        t = fr3 > fr4;
        /* 8c034506  bf/s 0x8c03452c; 8c034508  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        if (t) {
            /* 8c03450a  fmov fr4,fr7 */
            /* 8c03450c  fdiv fr3,fr7 */
            fr7 = fr4 / fr3;
            /* 8c03450e  mov r13,r4 */
            /* 8c034510  add #84,r4 */
            r4 = r13 + 84u;
            /* 8c034512  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c034514  mov r13,r6 */
            /* 8c034516  add #84,r6 */
            r6 = r13 + 84u;
            /* 8c034518  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c03451a  mov r6,r5 */
            /* 8c03451c  add #8,r5 */
            r5 = r6 + 8u;
            /* 8c03451e  fmov.s @r4,fr4 */
            /* 8c034520  fmul fr7,fr4 */
            fr4 = rdf32(r4) * fr7;
            /* 8c034522  fmul fr7,fr5 */
            fr5 = fr5 * fr7;
            /* 8c034524  fmul fr7,fr6 */
            fr6 = fr6 * fr7;
            /* 8c034526  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c034528  fmov.s fr6,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr6);
            /* 8c03452a  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
        }
        /* 8c03452c  mov #4,r0 */
        /* 8c03452e  fldi0 fr3 */
        /* 8c034530  fmov.s @(r0,r15),fr2 */
        /* 8c034532  fcmp/gt fr3,fr2 */
        /* 8c034534  bf 0x8c03455e */
        if (rdf32(r15 + 0x4u) > (0.0f)) {
            /* 8c034536  mov r13,r6 */
            /* 8c034538  add #72,r6 */
            r6 = r13 + 72u;
            /* 8c03453a  mov r13,r5 */
            /* 8c03453c  mov r6,r4 */
            /* 8c03453e  add #84,r5 */
            r5 = r13 + 84u;
            /* 8c034540  fmov.s @r4+,fr5 */
            fr5 = rdf32(r6);
            r4 = r6 + 4u;
            /* 8c034542  fmov.s @r5+,fr9 */
            fr9 = rdf32(r5);
            r5 += 4u;
            /* 8c034544  mova @(0x8c0345e8),r0 */
            /* 8c034546  fmov.s @r4+,fr7 */
            fr7 = rdf32(r4);
            r4 += 4u;
            /* 8c034548  fmov.s @r5+,fr8 */
            fr8 = rdf32(r5);
            r5 += 4u;
            /* 8c03454a  fmov.s @r0,fr10 */
            fr10 = rdf32(0x8c0345e8u);
            /* 8c03454c  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c03454e  fmov.s @r4,fr6 */
            fr6 = rdf32(r4);
            /* 8c034550  fmov fr10,fr0 */
            fr0 = fr10;
            /* 8c034552  fmac fr0,fr8,fr7 */
            fr7 = sh4_fmac(fr0, fr8, fr7);
            /* 8c034554  fmac fr0,fr4,fr6 */
            fr6 = sh4_fmac(fr0, fr4, fr6);
            /* 8c034556  fmac fr0,fr9,fr5 */
            fr5 = sh4_fmac(fr0, fr9, fr5);
            /* 8c034558  fmov.s fr6,@r4 */
            wrf32(r4, fr6);
            /* 8c03455a  fmov.s fr7,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr7);
            /* 8c03455c  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
        }
        /* 8c03455e  mov r13,r4 */
        r4 = r13;
        /* 8c034560  jsr @r12; 8c034562  add #108,r4 */
        r4 += 108u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.fr[5] = fr9;
        a.fr[6] = fr10;
        r0 = tc_call(r12, &a);
        fr0 = u2f(r0);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c034564  fsqrt fr0 */
        fr0 = sh4_fsqrt_rm(fr0);
        /* 8c034566  mov #8,r0 */
        r0 = 0x8u;
        /* 8c034568  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        /* 8c03456a  mova @(0x8c0345ec),r0 */
        /* 8c03456c  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c0345ecu);
        /* 8c03456e  fmov fr0,fr2 */
        fr2 = fr0;
        /* 8c034570  fcmp/gt fr3,fr2 */
        /* 8c034572  bf 0x8c03459e */
        if (fr2 > fr3) {
            /* 8c034574  fmov fr3,fr4 */
            /* 8c034576  fdiv fr2,fr4 */
            fr4 = fr3 / fr2;
            /* 8c034578  mov r13,r5 */
            /* 8c03457a  mov r13,r4 */
            r4 = r13;
            /* 8c03457c  add #108,r5 */
            r5 = r13 + 108u;
            /* 8c03457e  bsr 0x8c033ecc; 8c034580  add #108,r4 */
            r4 += 108u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.fr[5] = 0;
            a.fr[6] = 0;
            r0 = tc_call(0x8c033eccu, &a);
            r13 = sh4_r(13);
            /* 8c034582  mov.l @(0x8c0345f0),r3 */
            /* 8c034584  mov r13,r5 */
            /* 8c034586  mov r15,r4 */
            r4 = r15;
            /* 8c034588  add #36,r5 */
            r5 = r13 + 36u;
            /* 8c03458a  jsr @r3; 8c03458c  add #20,r4 */
            r4 += 20u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.fr[5] = 0;
            a.fr[6] = 0;
            r0 = tc_call(0x8c063082u, &a);
            r13 = sh4_r(13);
            /* 8c03458e  mov r15,r5 */
            /* 8c034590  mov.l @(0x8c0345f4),r2 */
            /* 8c034592  mov r13,r6 */
            /* 8c034594  mov r13,r4 */
            r4 = r13;
            /* 8c034596  add #108,r6 */
            r6 = r13 + 108u;
            /* 8c034598  add #20,r5 */
            r5 = r15 + 20u;
            /* 8c03459a  jsr @r2; 8c03459c  add #120,r4 */
            r4 += 120u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.fr[5] = 0;
            a.fr[6] = 0;
            r0 = tc_call(0x8c062d38u, &a);
            r12 = sh4_r(12); r13 = sh4_r(13);
        }
        /* 8c03459e  mov r13,r4 */
        r4 = r13;
        /* 8c0345a0  jsr @r12; 8c0345a2  add #120,r4 */
        r4 += 120u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        r0 = tc_call(r12, &a);
        fr0 = u2f(r0);
        r13 = sh4_r(13);
        /* 8c0345a4  fsqrt fr0 */
        fr0 = sh4_fsqrt_rm(fr0);
        /* 8c0345a6  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c0345a8  mov #16,r0 */
        r0 = 0x10u;
        /* 8c0345aa  fmov fr0,fr2 */
        /* 8c0345ac  fcmp/gt fr3,fr2 */
        t = fr0 > fr3;
        /* 8c0345ae  bf/s 0x8c0345d4; 8c0345b0  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        if (t) {
            /* 8c0345b2  mova @(0x8c0345e8),r0 */
            /* 8c0345b4  mov r13,r5 */
            /* 8c0345b6  fmov.s @r0,fr4 */
            fr4 = rdf32(0x8c0345e8u);
            /* 8c0345b8  mov r13,r4 */
            r4 = r13;
            /* 8c0345ba  add #120,r5 */
            r5 = r13 + 120u;
            /* 8c0345bc  bsr 0x8c033ecc; 8c0345be  add #96,r4 */
            r4 += 96u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = 0;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            a.fr[5] = 0;
            a.fr[6] = 0;
            r0 = tc_call(0x8c033eccu, &a);
            /* 8c0345c0  bra 0x8c0345d4; 8c0345c2  nop */
        }
    } else {
        /* 8c0344b2  bra 0x8c0345c4; 8c0344b4  nop */
        /* 8c0345c4  mov r13,r4 */
        r4 = r13;
        /* 8c0345c6  fldi0 fr4 */
        fr4 = 0.0f;
        /* 8c0345c8  bsr 0x8c033eb0; 8c0345ca  add #72,r4 */
        r4 += 72u;
        sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        r0 = tc_call(0x8c033eb0u, &a);
        r13 = sh4_r(13);
        /* 8c0345cc  mov r13,r4 */
        r4 = r13;
        /* 8c0345ce  fldi0 fr4 */
        fr4 = 0.0f;
        /* 8c0345d0  bsr 0x8c033eb0; 8c0345d2  add #96,r4 */
        r4 += 96u;
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        a.fr[5] = 0;
        a.fr[6] = 0;
        r0 = tc_call(0x8c033eb0u, &a);
    }
    /* 8c0345d4  add #56,r15 */
    r15 += 56u;
    /* 8c0345d6  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0345d8  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0345da  rts; 8c0345dc  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
