#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c012378(s32 param_2, u32 param_s2, u32 param_s5)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_s2;
    (void)param_s5;
    r4 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)macl; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c012378  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c01237a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c01237c  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c01237e  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c012380  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c012382  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c012384  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c012386  add #-128,r15 */
    r15 -= 128u;
    /* 8c012388  mov.w @(0x8c0123fc),r3 */
    /* 8c01238a  mov r4,r2 */
    /* 8c01238c  mov.l @(0x8c012408),r1 */
    /* 8c01238e  mul.l r3,r2 */
    macl = r4 * 0x26cu;
    /* 8c012390  mov.w @(0x8c0123fe),r0 */
    /* 8c012392  mov.w @(0x8c012402),r9 */
    /* 8c012394  mov.l r4,@(8,r15) */
    wr32(r15 + 8u, r4);
    /* 8c012396  mov r15,r4 */
    r4 = r15;
    /* 8c012398  sts macl,r12 */
    /* 8c01239a  add r1,r12 */
    r12 = macl + 0x8c0d5904u;
    /* 8c01239c  mov.l @(r0,r12),r10 */
    r10 = rd32(r12 + 0x84u);
    /* 8c01239e  mov.w @(0x8c012400),r0 */
    /* 8c0123a0  mov.l @(r0,r10),r11 */
    r11 = rd32(r10 + 0x108u);
    /* 8c0123a2  add #4,r0 */
    /* 8c0123a4  mov.l @(r0,r10),r8 */
    r8 = rd32(r10 + 0x10cu);
    /* 8c0123a6  mov #32,r0 */
    /* 8c0123a8  mov r11,r13 */
    r13 = r11;
    /* 8c0123aa  fmov.s @(r0,r13),fr6 */
    fr6 = rdf32(r11 + 0x20u);
    /* 8c0123ac  mov #20,r0 */
    /* 8c0123ae  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(r11 + 0x14u);
    /* 8c0123b0  mov #8,r0 */
    /* 8c0123b2  fmov.s @(r0,r13),fr4 */
    fr4 = rdf32(r11 + 0x8u);
    /* 8c0123b4  add r11,r9 */
    r9 = 0xa8u + r11;
    /* 8c0123b6  bsr 0x8c0115fe; 8c0123b8  add #116,r4 */
    r4 += 116u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c0115feu, &a);
    r9 = sh4_r(9);
    /* 8c0123ba  mov.l @(0x8c01240c),r2 */
    /* 8c0123bc  mov r15,r5 */
    /* 8c0123be  add #116,r5 */
    r5 = r15 + 116u;
    /* 8c0123c0  jsr @r2; 8c0123c2  mov r9,r4 */
    r4 = r9;
    a.r[0] = r9;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    /* 8c0123c4  mov r15,r5 */
    /* 8c0123c6  mov r15,r4 */
    r4 = r15;
    /* 8c0123c8  add #116,r5 */
    r5 = r15 + 116u;
    /* 8c0123ca  fmov fr0,fr4 */
    fr4 = fr0;
    /* 8c0123cc  bsr 0x8c01160c; 8c0123ce  add #104,r4 */
    r4 += 104u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c01160cu, &a);
    r13 = sh4_r(13);
    /* 8c0123d0  mov.w @(0x8c012404),r4 */
    r4 = 0xc0u;
    /* 8c0123d2  mov r13,r5 */
    /* 8c0123d4  add #36,r5 */
    r5 = r13 + 36u;
    /* 8c0123d6  bsr 0x8c011686; 8c0123d8  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c011686u, &a);
    fr0 = u2f(r0);
    r9 = sh4_r(9); r13 = sh4_r(13);
    /* 8c0123da  mov #16,r0 */
    r0 = 0x10u;
    /* 8c0123dc  mov.l @(0x8c012410),r3 */
    /* 8c0123de  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c0123e0  mov #32,r0 */
    /* 8c0123e2  fmov.s @(r0,r13),fr6 */
    fr6 = rdf32(r13 + 0x20u);
    /* 8c0123e4  mov #20,r0 */
    /* 8c0123e6  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(r13 + 0x14u);
    /* 8c0123e8  mov #8,r0 */
    /* 8c0123ea  fmov.s @(r0,r13),fr4 */
    fr4 = rdf32(r13 + 0x8u);
    /* 8c0123ec  jsr @r3; 8c0123ee  mov r9,r4 */
    r4 = r9;
    a.r[0] = r9;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c061394u, &a);
    fr0 = u2f(r0);
    r8 = sh4_r(8); r13 = sh4_r(13);
    /* 8c0123f0  fldi0 fr3 */
    /* 8c0123f2  fcmp/gt fr0,fr3 */
    /* 8c0123f4  bf 0x8c012414 */
    if ((0.0f) > fr0) {
        /* 8c0123f6  mov.w @(0x8c012406),r0 */
        r0 = 0x2f0u;
        /* 8c0123f8  bra 0x8c012416; 8c0123fa  nop */
    } else {
        /* 8c012414  mov.w @(0x8c0124fc),r0 */
        r0 = 0x2f4u;
    }
    /* 8c012416  mov.w @(0x8c0124fe),r5 */
    /* 8c012418  mov r13,r6 */
    /* 8c01241a  fmov.s @(r0,r8),fr2 */
    fr2 = rdf32(r0 + r8);
    /* 8c01241c  mov #12,r0 */
    r0 = 0xcu;
    /* 8c01241e  add r15,r5 */
    r5 = 0xc0u + r15;
    /* 8c012420  mov r15,r4 */
    r4 = r15;
    /* 8c012422  add #36,r6 */
    r6 = r13 + 36u;
    /* 8c012424  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c012426  bsr 0x8c011646; 8c012428  add #116,r4 */
    r4 += 116u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c011646u, &a);
    /* 8c01242a  mov.l @(0x8c012510),r2 */
    /* 8c01242c  mov r15,r5 */
    /* 8c01242e  mov r15,r4 */
    r4 = r15;
    /* 8c012430  add #116,r5 */
    r5 = r15 + 116u;
    /* 8c012432  jsr @r2; 8c012434  add #116,r4 */
    r4 += 116u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c0612f4u, &a);
    /* 8c012436  mov.l @(0x8c012514),r3 */
    /* 8c012438  mov r15,r5 */
    /* 8c01243a  mov r15,r4 */
    r4 = r15;
    /* 8c01243c  add #104,r5 */
    r5 = r15 + 104u;
    /* 8c01243e  jsr @r3; 8c012440  add #116,r4 */
    r4 += 116u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c0612ccu, &a);
    fr0 = u2f(r0);
    /* 8c012442  mov #12,r0 */
    /* 8c012444  mov r15,r5 */
    /* 8c012446  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0xcu);
    /* 8c012448  mov #12,r0 */
    r0 = 0xcu;
    /* 8c01244a  mov r15,r4 */
    r4 = r15;
    /* 8c01244c  add #116,r5 */
    r5 = r15 + 116u;
    /* 8c01244e  fdiv fr3,fr0 */
    fr0 = fr0 / fr3;
    /* 8c012450  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c012452  mova @(0x8c012518),r0 */
    /* 8c012454  fmov.s @r0,fr3 */
    /* 8c012456  mov #16,r0 */
    /* 8c012458  fmov.s @(r0,r15),fr4 */
    /* 8c01245a  fmul fr3,fr0 */
    /* 8c01245c  fsub fr0,fr4 */
    fr4 = rdf32(r15 + 0x10u) - (fr0 * rdf32(0x8c012518u));
    /* 8c01245e  bsr 0x8c01160c; 8c012460  add #116,r4 */
    r4 += 116u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c01160cu, &a);
    /* 8c012462  mov.w @(0x8c012500),r5 */
    /* 8c012464  mov r15,r6 */
    /* 8c012466  mov.l @(0x8c01251c),r2 */
    /* 8c012468  mov r15,r4 */
    r4 = r15;
    /* 8c01246a  add #116,r6 */
    r6 = r15 + 116u;
    /* 8c01246c  add r15,r5 */
    r5 = 0x9cu + r15;
    /* 8c01246e  jsr @r2; 8c012470  add #116,r4 */
    r4 += 116u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c062d5au, &a);
    r10 = sh4_r(10); r13 = sh4_r(13);
    /* 8c012472  mov.w @(0x8c012502),r0 */
    /* 8c012474  mov r15,r4 */
    r4 = r15;
    /* 8c012476  mov.l @(r0,r10),r10 */
    r10 = rd32(r10 + 0x108u);
    /* 8c012478  mov #28,r0 */
    /* 8c01247a  fmov.s @(r0,r13),fr6 */
    fr6 = rdf32(r13 + 0x1cu);
    /* 8c01247c  mov #16,r0 */
    /* 8c01247e  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(r13 + 0x10u);
    /* 8c012480  mov #4,r0 */
    /* 8c012482  fmov.s @(r0,r13),fr4 */
    fr4 = rdf32(r13 + 0x4u);
    /* 8c012484  bsr 0x8c0115fe; 8c012486  add #20,r4 */
    r4 += 20u;
    sh4_set_r(10, r10);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c0115feu, &a);
    /* 8c012488  mov.l @(0x8c012520),r2 */
    /* 8c01248a  mov r15,r5 */
    /* 8c01248c  mov r15,r4 */
    r4 = r15;
    /* 8c01248e  add #20,r5 */
    r5 = r15 + 20u;
    /* 8c012490  jsr @r2; 8c012492  add #68,r4 */
    r4 += 68u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c062310u, &a);
    /* 8c012494  mov.w @(0x8c012504),r0 */
    /* 8c012496  mov r15,r4 */
    r4 = r15;
    /* 8c012498  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0xbcu);
    /* 8c01249a  mov.w @(0x8c012506),r0 */
    /* 8c01249c  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0xb0u);
    /* 8c01249e  mov.w @(0x8c012508),r0 */
    /* 8c0124a0  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0xa4u);
    /* 8c0124a2  bsr 0x8c0115fe; 8c0124a4  add #20,r4 */
    r4 += 20u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c0115feu, &a);
    /* 8c0124a6  mov r15,r6 */
    /* 8c0124a8  mov r15,r7 */
    /* 8c0124aa  mov r15,r5 */
    r5 = r15;
    /* 8c0124ac  mov r15,r4 */
    r4 = r15;
    /* 8c0124ae  add #68,r7 */
    r7 = r15 + 68u;
    /* 8c0124b0  add #20,r6 */
    r6 = r15 + 20u;
    /* 8c0124b2  bsr 0x8c012664; 8c0124b4  add #4,r4 */
    r4 += 4u;
    a.r[0] = r4;
    a.r[1] = r15;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c012664u, &a);
    r11 = sh4_r(11); r13 = sh4_r(13);
    /* 8c0124b6  mov #28,r0 */
    /* 8c0124b8  mov.l @(0x8c012524),r3 */
    /* 8c0124ba  fmov.s @(r0,r13),fr6 */
    fr6 = rdf32(r13 + 0x1cu);
    /* 8c0124bc  mov #16,r0 */
    /* 8c0124be  fmov.s @(r0,r13),fr5 */
    fr5 = rdf32(r13 + 0x10u);
    /* 8c0124c0  mov #4,r0 */
    /* 8c0124c2  mov.w @(0x8c01250a),r4 */
    r4 = 0xccu;
    /* 8c0124c4  fmov.s @(r0,r13),fr4 */
    fr4 = rdf32(r13 + 0x4u);
    /* 8c0124c6  jsr @r3; 8c0124c8  add r11,r4 */
    r4 += r11;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c061394u, &a);
    fr0 = u2f(r0);
    r10 = sh4_r(10); r12 = sh4_r(12);
    /* 8c0124ca  mov.w @(0x8c01250c),r0 */
    /* 8c0124cc  fldi0 fr3 */
    /* 8c0124ce  fmov.s @(r0,r10),fr2 */
    /* 8c0124d0  fmov fr0,fr4 */
    /* 8c0124d2  fcmp/eq fr3,fr2 */
    t = rdf32(r10 + 0x138u) == (0.0f);
    /* 8c0124d4  fmov fr0,fr5 */
    fr5 = fr0;
    /* 8c0124d6  bt/s 0x8c0124e0; 8c0124d8  fneg fr5 */
    fr5 = -fr5;
    if (!t) {
        /* 8c0124da  mova @(0x8c012528),r0 */
        r0 = 0x8c012528u;
        /* 8c0124dc  bra 0x8c0124e4; 8c0124de  fmov.s @r0,fr2 */
        fr2 = rdf32(r0);
    } else {
        /* 8c0124e0  mova @(0x8c01252c),r0 */
        /* 8c0124e2  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c01252cu);
    }
    /* 8c0124e4  mov.w @(0x8c01250e),r0 */
    /* 8c0124e6  fmov fr5,fr4 */
    fr4 = fr5;
    /* 8c0124e8  fmov.s @(r0,r10),fr1 */
    fr1 = rdf32(r10 + 0x120u);
    /* 8c0124ea  mova @(0x8c012530),r0 */
    r0 = 0x8c012530u;
    /* 8c0124ec  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c0124ee  fmul fr2,fr1 */
    /* 8c0124f0  fdiv fr1,fr4 */
    fr4 = fr4 / (fr1 * fr2);
    /* 8c0124f2  fcmp/gt fr3,fr4 */
    t = fr4 > fr3;
    /* 8c0124f4  bf/s 0x8c012534; 8c0124f6  fmov.s @r0,fr5 */
    fr5 = rdf32(r0);
    if (t) {
        /* 8c0124f8  bra 0x8c01253c; 8c0124fa  fmul fr5,fr4 */
        fr4 = fr4 * fr5;
    } else {
        /* 8c012534  fldi1 fr2 */
        /* 8c012536  fneg fr2 */
        /* 8c012538  fcmp/gt fr4,fr2 */
        /* 8c01253a  fmul fr5,fr4 */
        fr4 = fr4 * fr5;
    }
    /* 8c01253c  mov.w @(0x8c012636),r0 */
    /* 8c01253e  mov r15,r5 */
    /* 8c012540  fmov fr4,fr2 */
    fr2 = fr4;
    /* 8c012542  add #68,r5 */
    r5 = r15 + 68u;
    /* 8c012544  mov.l @(r0,r12),r3 */
    r3 = rd32(r12 + 0x1bcu);
    /* 8c012546  mova @(0x8c012648),r0 */
    /* 8c012548  fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c012648u);
    /* 8c01254a  lds r3,fpul */
    fpul = r3;
    /* 8c01254c  mov.w @(0x8c012636),r0 */
    /* 8c01254e  mov.w @(0x8c012638),r4 */
    r4 = 0x9cu;
    /* 8c012550  float fpul,fr3 */
    /* 8c012552  fsub fr4,fr3 */
    /* 8c012554  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, (((f32)(s32)fpul) - fr4), fr2);
    /* 8c012556  fmov fr2,fr4 */
    /* 8c012558  ftrc fr4,fpul */
    fpul = (u32)sh4_ftrc(fr2);
    /* 8c01255a  sts fpul,r3 */
    /* 8c01255c  mov.l r3,@(r0,r12) */
    wr32(r12 + 0x1bcu, fpul);
    /* 8c01255e  mov.l @r15,r2 */
    r2 = rd32(r15);
    /* 8c012560  mov.l @(r0,r12),r3 */
    r3 = rd32(r12 + 0x1bcu);
    /* 8c012562  add r3,r2 */
    r2 += r3;
    /* 8c012564  mov.l r2,@r15 */
    wr32(r15, r2);
    /* 8c012566  mov r2,r7 */
    /* 8c012568  mov.l @(4,r15),r6 */
    r6 = rd32(r15 + 4u);
    /* 8c01256a  bsr 0x8c011694; 8c01256c  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r2;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c011694u, &a);
    r12 = sh4_r(12);
    /* 8c01256e  mov.w @(0x8c012636),r0 */
    /* 8c012570  mov r15,r5 */
    /* 8c012572  mov r15,r4 */
    r4 = r15;
    /* 8c012574  add #68,r5 */
    r5 = r15 + 68u;
    /* 8c012576  mov.l @(r0,r12),r2 */
    r2 = rd32(r12 + 0x1bcu);
    /* 8c012578  mova @(0x8c01264c),r0 */
    /* 8c01257a  fmov.s @r0,fr2 */
    fr2 = rdf32(0x8c01264cu);
    /* 8c01257c  lds r2,fpul */
    fpul = r2;
    /* 8c01257e  mov.l @r15,r2 */
    r2 = rd32(r15);
    /* 8c012580  float fpul,fr3 */
    /* 8c012582  fmul fr2,fr3 */
    /* 8c012584  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc((((f32)(s32)fpul) * fr2));
    /* 8c012586  sts fpul,r3 */
    r3 = fpul;
    /* 8c012588  add r3,r2 */
    r2 += r3;
    /* 8c01258a  mov.l r2,@r15 */
    wr32(r15, r2);
    /* 8c01258c  mov r2,r7 */
    /* 8c01258e  mov.l @(4,r15),r6 */
    r6 = rd32(r15 + 4u);
    /* 8c012590  bsr 0x8c011694; 8c012592  add #32,r4 */
    r4 += 32u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r2;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c011694u, &a);
    /* 8c012594  mov r15,r5 */
    /* 8c012596  mov.l @(0x8c012650),r2 */
    /* 8c012598  mov r15,r6 */
    /* 8c01259a  mov r15,r4 */
    r4 = r15;
    /* 8c01259c  add #116,r6 */
    r6 = r15 + 116u;
    /* 8c01259e  add #32,r5 */
    r5 = r15 + 32u;
    /* 8c0125a0  jsr @r2; 8c0125a2  add #116,r4 */
    r4 += 116u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c062d38u, &a);
    r13 = sh4_r(13);
    /* 8c0125a4  mov r15,r5 */
    /* 8c0125a6  mov.w @(0x8c01263a),r4 */
    r4 = 0xc0u;
    /* 8c0125a8  mov r13,r6 */
    /* 8c0125aa  add #116,r5 */
    r5 = r15 + 116u;
    /* 8c0125ac  add #36,r6 */
    r6 = r13 + 36u;
    /* 8c0125ae  bsr 0x8c011626; 8c0125b0  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c011626u, &a);
    r8 = sh4_r(8); r12 = sh4_r(12);
    /* 8c0125b2  mov.w @(0x8c012638),r2 */
    /* 8c0125b4  mov.w @(0x8c01263c),r3 */
    /* 8c0125b6  add r15,r2 */
    r2 = 0x9cu + r15;
    /* 8c0125b8  mov.l @(4,r2),r0 */
    r0 = rd32(r2 + 4u);
    /* 8c0125ba  add r12,r3 */
    r3 = 0x184u + r12;
    /* 8c0125bc  mov.l @r2,r1 */
    /* 8c0125be  mov.l r1,@r3 */
    wr32(r3, rd32(r2));
    /* 8c0125c0  mov.l r0,@(4,r3) */
    wr32(r3 + 4u, r0);
    /* 8c0125c2  mov.l @(12,r2),r0 */
    r0 = rd32(r2 + 12u);
    /* 8c0125c4  mov.l @(8,r2),r1 */
    /* 8c0125c6  mov.l r1,@(8,r3) */
    wr32(r3 + 8u, rd32(r2 + 8u));
    /* 8c0125c8  mov.l r0,@(12,r3) */
    wr32(r3 + 12u, r0);
    /* 8c0125ca  mov.l @(20,r2),r0 */
    r0 = rd32(r2 + 20u);
    /* 8c0125cc  mov.l @(16,r2),r1 */
    /* 8c0125ce  mov.l r1,@(16,r3) */
    wr32(r3 + 16u, rd32(r2 + 16u));
    /* 8c0125d0  mov.l r0,@(20,r3) */
    wr32(r3 + 20u, r0);
    /* 8c0125d2  mov.l @(28,r2),r0 */
    r0 = rd32(r2 + 28u);
    /* 8c0125d4  mov.l @(24,r2),r1 */
    /* 8c0125d6  mov.l r1,@(24,r3) */
    wr32(r3 + 24u, rd32(r2 + 24u));
    /* 8c0125d8  mov.l r0,@(28,r3) */
    wr32(r3 + 28u, r0);
    /* 8c0125da  mov.l @(36,r2),r0 */
    r0 = rd32(r2 + 36u);
    /* 8c0125dc  mov.l @(32,r2),r1 */
    /* 8c0125de  mov.l r1,@(32,r3) */
    wr32(r3 + 32u, rd32(r2 + 32u));
    /* 8c0125e0  mov.l r0,@(36,r3) */
    wr32(r3 + 36u, r0);
    /* 8c0125e2  mov.l @(44,r2),r0 */
    r0 = rd32(r2 + 44u);
    /* 8c0125e4  mov.l @(40,r2),r1 */
    /* 8c0125e6  mov.l r1,@(40,r3) */
    wr32(r3 + 40u, rd32(r2 + 40u));
    /* 8c0125e8  mov.l r0,@(44,r3) */
    wr32(r3 + 44u, r0);
    /* 8c0125ea  mov.w @(0x8c01263e),r0 */
    /* 8c0125ec  mov.l @(r0,r12),r3 */
    /* 8c0125ee  tst r3,r3 */
    /* 8c0125f0  bf 0x8c0125fa */
    /* 8c0125f2  mov.w @(0x8c012640),r0 */
    /* 8c0125f4  mov.l @(r0,r8),r3 */
    /* 8c0125f6  tst r3,r3 */
    /* 8c0125f8  bt 0x8c01260c */
    if (rd32(r12 + 0x23cu) != 0 || rd32(r8 + 0x2b8u) != 0) {
        /* 8c0125fa  mova @(0x8c012654),r0 */
        /* 8c0125fc  mov.w @(0x8c012638),r4 */
        r4 = 0x9cu;
        /* 8c0125fe  mov.l @(0x8c012658),r3 */
        /* 8c012600  mov.l @(8,r15),r5 */
        r5 = rd32(r15 + 8u);
        /* 8c012602  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c012654u);
        /* 8c012604  jsr @r3; 8c012606  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c012a6eu, &a);
        /* 8c012608  bra 0x8c01261a; 8c01260a  nop */
    } else {
        /* 8c01260c  mova @(0x8c01265c),r0 */
        /* 8c01260e  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c01265cu);
        /* 8c012610  mov.w @(0x8c012642),r0 */
        /* 8c012612  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0xc4u);
        /* 8c012614  mov.w @(0x8c012642),r0 */
        r0 = 0xc4u;
        /* 8c012616  fsub fr3,fr2 */
        fr2 = fr2 - fr3;
        /* 8c012618  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
    }
    /* 8c01261a  mov.l @(0x8c012660),r3 */
    /* 8c01261c  mov.w @(0x8c012638),r4 */
    r4 = 0x9cu;
    /* 8c01261e  jsr @r3; 8c012620  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c0610f6u, &a);
    /* 8c012622  mov.w @(0x8c012644),r1 */
    /* 8c012624  add r1,r15 */
    r15 += 0x80u;
    /* 8c012626  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c012628  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c01262a  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c01262c  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c01262e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c012630  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c012632  rts; 8c012634  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
