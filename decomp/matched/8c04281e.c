#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c04281e(s32 param_r4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c04281e  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c042820  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c042822  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c042824  add #-40,r15 */
    r15 -= 40u;
    /* 8c042826  mov r4,r12 */
    r12 = r4;
    /* 8c042828  mov.l @(36,r12),r2 */
    r2 = rd32(r4 + 36u);
    /* 8c04282a  mov r15,r3 */
    /* 8c04282c  mov #12,r0 */
    r0 = 0xcu;
    /* 8c04282e  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c042830  add #28,r3 */
    r3 = r15 + 28u;
    /* 8c042832  mov.l @(40,r12),r1 */
    r1 = rd32(r4 + 40u);
    /* 8c042834  mov.l r2,@r3 */
    wr32(r3, r2);
    /* 8c042836  mov.l r1,@(4,r3) */
    wr32(r3 + 4u, r1);
    /* 8c042838  mov.l @(44,r12),r2 */
    /* 8c04283a  mov.l r2,@(8,r3) */
    wr32(r3 + 8u, rd32(r4 + 44u));
    /* 8c04283c  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c04283e  mova @(0x8c042914),r0 */
    /* 8c042840  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c042914u);
    /* 8c042842  bra 0x8c0428ee; 8c042844  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    for (;;) {
        /* 8c0428ee  mova @(0x8c04291c),r0 */
        /* 8c0428f0  fmov.s @r15,fr3 */
        /* 8c0428f2  fmov.s @r0,fr4 */
        /* 8c0428f4  fcmp/gt fr3,fr4 */
        /* 8c0428f6  bt 0x8c042846 */
        if (!(rdf32(0x8c04291cu) > rdf32(r15))) break;
        /* 8c042846  mov r12,r4 */
        /* 8c042848  mov r12,r6 */
        /* 8c04284a  add #60,r4 */
        r4 = r12 + 60u;
        /* 8c04284c  fmov.s @r15,fr10 */
        fr10 = rdf32(r15);
        /* 8c04284e  add #72,r6 */
        r6 = r12 + 72u;
        /* 8c042850  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c042852  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c042854  mov r15,r7 */
        /* 8c042856  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c042858  add #16,r7 */
        r7 = r15 + 16u;
        /* 8c04285a  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c04285c  mov r7,r5 */
        /* 8c04285e  fmov fr10,fr0 */
        fr0 = fr10;
        /* 8c042860  fmac fr0,fr7,fr9 */
        fr9 = sh4_fmac(fr0, fr7, fr9);
        /* 8c042862  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c042864  fmac fr0,fr6,fr8 */
        fr8 = sh4_fmac(fr0, fr6, fr8);
        /* 8c042866  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c042868  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c04286a  mov r12,r4 */
        /* 8c04286c  add #48,r4 */
        r4 = r12 + 48u;
        /* 8c04286e  fmac fr0,fr4,fr5 */
        fr5 = sh4_fmac(fr0, fr4, fr5);
        /* 8c042870  mov r15,r6 */
        /* 8c042872  add #16,r6 */
        r6 = r15 + 16u;
        /* 8c042874  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c042876  fmov.s fr8,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr8);
        /* 8c042878  fmov.s fr9,@r7 */
        wrf32(r7, fr9);
        /* 8c04287a  mov r15,r7 */
        /* 8c04287c  add #16,r7 */
        r7 = r15 + 16u;
        /* 8c04287e  fmov.s @r4+,fr9 */
        fr9 = rdf32(r4);
        r4 += 4u;
        /* 8c042880  mov r7,r5 */
        /* 8c042882  fmov.s @r15,fr10 */
        fr10 = rdf32(r15);
        /* 8c042884  add #8,r5 */
        r5 = r7 + 8u;
        /* 8c042886  fmov.s @r6+,fr7 */
        fr7 = rdf32(r6);
        r6 += 4u;
        /* 8c042888  fmov.s @r4+,fr8 */
        fr8 = rdf32(r4);
        r4 += 4u;
        /* 8c04288a  fmov.s @r6+,fr6 */
        fr6 = rdf32(r6);
        r6 += 4u;
        /* 8c04288c  fmov.s @r4,fr5 */
        fr5 = rdf32(r4);
        /* 8c04288e  mov r15,r4 */
        r4 = r15;
        /* 8c042890  fmov.s @r6,fr4 */
        fr4 = rdf32(r6);
        /* 8c042892  mov r15,r6 */
        /* 8c042894  fmov fr10,fr0 */
        fr0 = fr10;
        /* 8c042896  fmac fr0,fr6,fr8 */
        fr8 = sh4_fmac(fr0, fr6, fr8);
        /* 8c042898  fmac fr0,fr4,fr5 */
        fr5 = sh4_fmac(fr0, fr4, fr5);
        /* 8c04289a  add #16,r6 */
        r6 = r15 + 16u;
        /* 8c04289c  fmac fr0,fr7,fr9 */
        fr9 = sh4_fmac(fr0, fr7, fr9);
        /* 8c04289e  fmov.s fr5,@r5 */
        wrf32(r5, fr5);
        /* 8c0428a0  fmov.s fr8,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr8);
        /* 8c0428a2  mov r12,r5 */
        /* 8c0428a4  add #36,r5 */
        r5 = r12 + 36u;
        /* 8c0428a6  fmov.s fr9,@r7 */
        wrf32(r7, fr9);
        /* 8c0428a8  fmov.s @r15,fr4 */
        fr4 = rdf32(r15);
        /* 8c0428aa  bsr 0x8c042362; 8c0428ac  add #16,r4 */
        r4 += 16u;
        sh4_set_r(12, r12);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c042362u, &a);
        /* 8c0428ae  mov r15,r5 */
        /* 8c0428b0  mov r15,r6 */
        /* 8c0428b2  mov r15,r4 */
        r4 = r15;
        /* 8c0428b4  add #16,r5 */
        r5 = r15 + 16u;
        /* 8c0428b6  add #28,r6 */
        r6 = r15 + 28u;
        /* 8c0428b8  bsr 0x8c042324; 8c0428ba  add #4,r4 */
        r4 += 4u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = 0;
        r0 = tc_call(0x8c042324u, &a);
        /* 8c0428bc  mov.l @(0x8c042918),r13 */
        r13 = 0x8c0612e4u;
        /* 8c0428be  mov r15,r4 */
        r4 = r15;
        /* 8c0428c0  jsr @r13; 8c0428c2  add #4,r4 */
        r4 += 4u;
        sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = 0;
        r0 = tc_call(0x8c0612e4u, &a);
        fr0 = u2f(r0);
        r12 = sh4_r(12);
        /* 8c0428c4  fsqrt fr0 */
        fr0 = sh4_fsqrt_rm(fr0);
        /* 8c0428c6  mov #12,r0 */
        r0 = 0xcu;
        /* 8c0428c8  fmov.s @(r0,r12),fr3 */
        fr3 = rdf32(r12 + 0xcu);
        /* 8c0428ca  mov r15,r3 */
        /* 8c0428cc  add #16,r3 */
        r3 = r15 + 16u;
        /* 8c0428ce  mov r15,r2 */
        /* 8c0428d0  add #28,r2 */
        r2 = r15 + 28u;
        /* 8c0428d2  fmov fr0,fr4 */
        /* 8c0428d4  fadd fr4,fr3 */
        fr3 = fr3 + fr0;
        /* 8c0428d6  fmov.s fr3,@(r0,r12) */
        wrf32(r0 + r12, fr3);
        /* 8c0428d8  mov.l @(4,r3),r0 */
        r0 = rd32(r3 + 4u);
        /* 8c0428da  mov.l @r3,r1 */
        /* 8c0428dc  mov.l r1,@r2 */
        wr32(r2, rd32(r3));
        /* 8c0428de  mov.l r0,@(4,r2) */
        wr32(r2 + 4u, r0);
        /* 8c0428e0  mova @(0x8c042914),r0 */
        /* 8c0428e2  mov.l @(8,r3),r1 */
        /* 8c0428e4  mov.l r1,@(8,r2) */
        wr32(r2 + 8u, rd32(r3 + 8u));
        /* 8c0428e6  fmov.s @r15,fr2 */
        /* 8c0428e8  fmov.s @r0,fr3 */
        /* 8c0428ea  fadd fr3,fr2 */
        fr2 = rdf32(r15) + rdf32(0x8c042914u);
        /* 8c0428ec  fmov.s fr2,@r15 */
        wrf32(r15, fr2);
    }
    /* 8c0428f8  add #40,r15 */
    r15 += 40u;
    /* 8c0428fa  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0428fc  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0428fe  rts; 8c042900  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
