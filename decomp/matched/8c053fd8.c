#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c053fd8(u32 param_r4, u32 param_r5, u32 param_r6)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, fl_ = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fl_; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c053fd8  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c053fda  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c053fdc  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c053fde  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c053fe0  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c053fe2  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c053fe4  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c053fe6  add #-28,r15 */
    r15 -= 28u;
    /* 8c053fe8  mov r4,r8 */
    r8 = r4;
    /* 8c053fea  mov r4,r3 */
    r3 = r4;
    /* 8c053fec  fldi0 fr5 */
    fr5 = 0.0f;
    /* 8c053fee  mov r8,r4 */
    /* 8c053ff0  fmov fr5,fr4 */
    fr4 = fr5;
    /* 8c053ff2  add #8,r4 */
    r4 = r8 + 8u;
    /* 8c053ff4  add #12,r3 */
    r3 += 12u;
    /* 8c053ff6  mov.l @(0x8c054068),r2 */
    r2 = 0x8c0fc3d4u;
    /* 8c053ff8  mov.l r5,@(24,r15) */
    wr32(r15 + 24u, r5);
    /* 8c053ffa  mov.l r6,@(12,r15) */
    wr32(r15 + 12u, param_r6);
    /* 8c053ffc  mov.l r3,@(8,r15) */
    wr32(r15 + 8u, r3);
    /* 8c053ffe  fmov.s fr4,@r8 */
    wrf32(r8, fr4);
    /* 8c054000  fmov.s fr4,@r4 */
    wrf32(r4, fr4);
    /* 8c054002  fmov.s fr4,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr4);
    /* 8c054004  mov.l @(8,r15),r4 */
    r4 = rd32(r15 + 8u);
    /* 8c054006  mov.l @(8,r15),r3 */
    r3 = rd32(r15 + 8u);
    /* 8c054008  add #8,r4 */
    r4 += 8u;
    /* 8c05400a  fmov.s fr4,@r3 */
    wrf32(r3, fr4);
    /* 8c05400c  fmov.s fr4,@r4 */
    wrf32(r4, fr4);
    /* 8c05400e  fmov.s fr4,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr4);
    /* 8c054010  bra 0x8c054228; 8c054012  mov.l @r2,r13 */
    r13 = rd32(r2);
    while (r13 != 0) {
        /* 8c054228  tst r13,r13 */
        /* 8c05422a  bt 0x8c054230 */
        /* 8c05422c  bra 0x8c054014; 8c05422e  nop */
        /* 8c054014  mov.l @(48,r13),r11 */
        r11 = rd32(r13 + 48u);
        /* 8c054016  mov.l @(0x8c054080),r4 */
        /* 8c054018  mov r11,r2 */
        /* 8c05401a  tst r4,r2 */
        /* 8c05401c  bf 0x8c054022 */
        if ((r11 & 0x80000000u) != 0) {
            /* 8c054022  mov.l @(0x8c054088),r12 */
            r12 = 0x8c063588u;
            /* 8c054024  mov r11,r3 */
            /* 8c054026  mov #1,r4 */
            r4 = 0x1u;
            /* 8c054028  mov.l @(0x8c054098),r9 */
            r9 = 0x8c061270u;
            /* 8c05402a  mov.l @(0x8c05409c),r10 */
            r10 = 0x8c0fc3c0u;
            /* 8c05402c  tst r4,r3 */
            /* 8c05402e  bt 0x8c0540a0 */
            do {
                if ((r11 & 0x1u) == 0) {
                    /* 8c0540a0  jsr @r12; 8c0540a2  mov.l @(24,r15),r4 */
                    r4 = rd32(r15 + 24u);
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = param_r6;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.fr[4] = fr8;
                    a.fr[5] = fr9;
                    a.fr[6] = fr10;
                    r0 = tc_call(r12, &a);
                    r13 = sh4_r(13);
                    /* 8c0540a4  mov.l @(0x8c0542a8),r12 */
                    r12 = 0x8c063606u;
                    /* 8c0540a6  mov r13,r4 */
                    r4 = r13;
                    /* 8c0540a8  jsr @r12; 8c0540aa  add #88,r4 */
                    r4 += 88u;
                    sh4_set_r(12, r12);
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
                    r0 = tc_call(0x8c063606u, &a);
                    /* 8c0540ac  mov.l @(0x8c0542ac),r12 */
                    r12 = 0x8c061208u;
                    /* 8c0540ae  jsr @r12; 8c0540b0  nop */
                    sh4_set_r(12, r12);
                    a.r[0] = 0;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.fr[4] = 0;
                    a.fr[5] = 0;
                    a.fr[6] = 0;
                    r0 = tc_call(0x8c061208u, &a);
                    fr0 = u2f(r0);
                    r8 = sh4_r(8); r9 = sh4_r(9); r13 = sh4_r(13);
                    /* 8c0540b2  mov #20,r0 */
                    r0 = 0x14u;
                    /* 8c0540b4  fmov.s fr0,@(r0,r15) */
                    wrf32(r0 + r15, fr0);
                    /* 8c0540b6  mov #80,r0 */
                    /* 8c0540b8  fmov.s @(r0,r13),fr3 */
                    /* 8c0540ba  fcmp/gt fr0,fr3 */
                    /* 8c0540bc  bt 0x8c0540c2 */
                    if (!(rdf32(r13 + 0x50u) > fr0)) {
                        /* 8c0540be  bra 0x8c054224; 8c0540c0  nop */
                        fl_ = 1u;
                        break;
                    }
                    /* 8c0540c2  mov #20,r0 */
                    /* 8c0540c4  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x14u);
                    /* 8c0540c6  mov #16,r0 */
                    r0 = 0x10u;
                    /* 8c0540c8  fsrra fr3 */
                    fr3 = sh4_fsrra(fr3);
                    /* 8c0540ca  fmov.s fr3,@(r0,r15) */
                    wrf32(r0 + r15, fr3);
                    /* 8c0540cc  jsr @r9; 8c0540ce  mov.l @(12,r15),r4 */
                    r4 = rd32(r15 + 12u);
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
                    r0 = tc_call(r9, &a);
                    fr0 = u2f(r0);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                    /* 8c0540d0  mov #4,r0 */
                    r0 = 0x4u;
                    /* 8c0540d2  fmov.s fr0,@(r0,r15) */
                    wrf32(r0 + r15, fr0);
                    /* 8c0540d4  mov.l @r10,r3 */
                    /* 8c0540d6  tst r3,r3 */
                    /* 8c0540d8  bf 0x8c0540e0 */
                    if (rd32(r10) == 0) {
                        /* 8c0540da  mov #4,r0 */
                        r0 = 0x4u;
                        /* 8c0540dc  fneg fr0 */
                        fr0 = -fr0;
                        /* 8c0540de  fmov.s fr0,@(r0,r15) */
                        wrf32(r0 + r15, fr0);
                    }
                    /* 8c0540e0  mova @(0x8c0542b0),r0 */
                    /* 8c0540e2  fmov.s @r0,fr3 */
                    /* 8c0540e4  mov #4,r0 */
                    /* 8c0540e6  fmov.s @(r0,r15),fr2 */
                    /* 8c0540e8  fcmp/gt fr3,fr2 */
                    /* 8c0540ea  bt 0x8c0540f0 */
                    if (!(rdf32(r15 + 0x4u) > rdf32(0x8c0542b0u))) {
                        /* 8c0540ec  bra 0x8c054224; 8c0540ee  nop */
                        fl_ = 1u;
                        break;
                    }
                    /* 8c0540f0  mov #8,r4 */
                    /* 8c0540f2  tst r4,r11 */
                    /* 8c0540f4  bt 0x8c054152 */
                    if ((r11 & 0x8u) != 0) {
                        /* 8c0540f6  mov r13,r4 */
                        r4 = r13;
                        /* 8c0540f8  jsr @r9; 8c0540fa  add #100,r4 */
                        r4 += 100u;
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
                        r0 = tc_call(r9, &a);
                        fr0 = u2f(r0);
                        r8 = sh4_r(8); r13 = sh4_r(13);
                        /* 8c0540fc  mova @(0x8c0542b0),r0 */
                        /* 8c0540fe  fmov.s fr0,@r15 */
                        wrf32(r15, fr0);
                        /* 8c054100  fmov.s @r0,fr3 */
                        /* 8c054102  fcmp/gt fr3,fr0 */
                        /* 8c054104  bt 0x8c05410a */
                        if (!(fr0 > rdf32(0x8c0542b0u))) {
                            /* 8c054106  bra 0x8c054224; 8c054108  nop */
                            fl_ = 1u;
                            break;
                        }
                        /* 8c05410a  fmov.s @r15,fr4 */
                        fr4 = rdf32(r15);
                        /* 8c05410c  mov r13,r4 */
                        r4 = r13;
                        /* 8c05410e  mov.l @(0x8c0542b4),r12 */
                        r12 = 0x8c0612b0u;
                        /* 8c054110  jsr @r12; 8c054112  add #100,r4 */
                        r4 += 100u;
                        sh4_set_r(12, r12);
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
                        r0 = tc_call(0x8c0612b0u, &a);
                        fr0 = u2f(r0);
                        r8 = sh4_r(8); r13 = sh4_r(13);
                        /* 8c054114  fmov.s @r15,fr3 */
                        fr3 = rdf32(r15);
                        /* 8c054116  mov #68,r0 */
                        /* 8c054118  fmov fr0,fr5 */
                        fr5 = fr0;
                        /* 8c05411a  fmov fr3,fr2 */
                        /* 8c05411c  fmul fr3,fr2 */
                        fr2 = fr3 * fr3;
                        /* 8c05411e  fmov fr2,fr3 */
                        fr3 = fr2;
                        /* 8c054120  fmov.s fr2,@r15 */
                        wrf32(r15, fr2);
                        /* 8c054122  fmov.s @(r0,r13),fr2 */
                        /* 8c054124  mova @(0x8c0542b0),r0 */
                        /* 8c054126  fmul fr3,fr2 */
                        /* 8c054128  fmov fr2,fr4 */
                        /* 8c05412a  fsub fr5,fr4 */
                        fr4 = (rdf32(r13 + 0x44u) * fr3) - fr5;
                        /* 8c05412c  fmov.s @r0,fr2 */
                        /* 8c05412e  fcmp/gt fr2,fr4 */
                        /* 8c054130  bf 0x8c054224 */
                        if (!(fr4 > rdf32(0x8c0542b0u))) {
                            fl_ = 1u;
                            break;
                        }
                        /* 8c054132  mov #64,r0 */
                        /* 8c054134  fmov.s @r15,fr3 */
                        /* 8c054136  fmov.s @(r0,r13),fr2 */
                        /* 8c054138  fmul fr3,fr2 */
                        fr2 = rdf32(r13 + 0x40u) * rdf32(r15);
                        /* 8c05413a  fcmp/gt fr2,fr5 */
                        /* 8c05413c  bf 0x8c054152 */
                        if (fr5 > fr2) {
                            /* 8c05413e  mov #72,r0 */
                            /* 8c054140  fmov.s @r15,fr3 */
                            /* 8c054142  fmov.s @(r0,r13),fr2 */
                            /* 8c054144  mov #16,r0 */
                            /* 8c054146  fmul fr3,fr2 */
                            /* 8c054148  fdiv fr2,fr4 */
                            fr4 = fr4 / (rdf32(r13 + 0x48u) * rdf32(r15));
                            /* 8c05414a  fmov.s @(r0,r15),fr2 */
                            fr2 = rdf32(r15 + 0x10u);
                            /* 8c05414c  mov #16,r0 */
                            r0 = 0x10u;
                            /* 8c05414e  fmul fr4,fr2 */
                            fr2 = fr2 * fr4;
                            /* 8c054150  fmov.s fr2,@(r0,r15) */
                            wrf32(r0 + r15, fr2);
                        }
                    }
                    /* 8c054152  mov #76,r0 */
                    /* 8c054154  fmov.s @(r0,r13),fr3 */
                    /* 8c054156  mov #20,r0 */
                    /* 8c054158  fmov.s @(r0,r15),fr2 */
                    /* 8c05415a  fcmp/gt fr3,fr2 */
                    /* 8c05415c  bf 0x8c054178 */
                    if (rdf32(r15 + 0x14u) > rdf32(r13 + 0x4cu)) {
                        /* 8c05415e  mov #20,r0 */
                        /* 8c054160  fmov.s @(r0,r15),fr3 */
                        /* 8c054162  mov #80,r0 */
                        /* 8c054164  fmov.s @(r0,r13),fr2 */
                        /* 8c054166  mov #84,r0 */
                        /* 8c054168  fsub fr3,fr2 */
                        /* 8c05416a  fmov.s @(r0,r13),fr3 */
                        /* 8c05416c  mov #16,r0 */
                        /* 8c05416e  fmul fr3,fr2 */
                        fr2 = (rdf32(r13 + 0x50u) - rdf32(r15 + 0x14u)) * rdf32(r13 + 0x54u);
                        /* 8c054170  fmov.s @(r0,r15),fr3 */
                        fr3 = rdf32(r15 + 0x10u);
                        /* 8c054172  mov #16,r0 */
                        r0 = 0x10u;
                        /* 8c054174  fmul fr2,fr3 */
                        fr3 = fr3 * fr2;
                        /* 8c054176  fmov.s fr3,@(r0,r15) */
                        wrf32(r0 + r15, fr3);
                    }
                    /* 8c054178  mov #16,r0 */
                    /* 8c05417a  fmov.s @(r0,r15),fr3 */
                    fr3 = rdf32(r15 + 0x10u);
                    /* 8c05417c  mov #4,r0 */
                    /* 8c05417e  fmov.s @(r0,r15),fr2 */
                    fr2 = rdf32(r15 + 0x4u);
                    /* 8c054180  mov #4,r0 */
                    r0 = 0x4u;
                    /* 8c054182  fmul fr3,fr2 */
                    fr2 = fr2 * fr3;
                    /* 8c054184  fmov.s fr2,@(r0,r15) */
                    wrf32(r0 + r15, fr2);
                    /* 8c054186  mova @(0x8c0542b0),r0 */
                    /* 8c054188  fmov.s @r0,fr1 */
                    /* 8c05418a  fcmp/gt fr1,fr2 */
                    /* 8c05418c  bf 0x8c0541b2 */
                    if (!(fr2 > rdf32(0x8c0542b0u))) break;
                } else {
                    /* 8c054030  mov r13,r4 */
                    r4 = r13;
                    /* 8c054032  jsr @r12; 8c054034  add #100,r4 */
                    r4 += 100u;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = param_r6;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    a.fr[2] = fr6;
                    a.fr[3] = fr7;
                    a.fr[4] = fr8;
                    a.fr[5] = fr9;
                    a.fr[6] = fr10;
                    r0 = tc_call(r12, &a);
                    r9 = sh4_r(9);
                    /* 8c054036  jsr @r9; 8c054038  mov.l @(12,r15),r4 */
                    r4 = rd32(r15 + 12u);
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
                    r0 = tc_call(r9, &a);
                    fr0 = u2f(r0);
                    r8 = sh4_r(8); r10 = sh4_r(10); r13 = sh4_r(13);
                    /* 8c05403a  mov #4,r0 */
                    r0 = 0x4u;
                    /* 8c05403c  fmov.s fr0,@(r0,r15) */
                    wrf32(r0 + r15, fr0);
                    /* 8c05403e  mov.l @r10,r3 */
                    /* 8c054040  tst r3,r3 */
                    /* 8c054042  bf 0x8c05404a */
                    if (rd32(r10) == 0) {
                        /* 8c054044  mov #4,r0 */
                        r0 = 0x4u;
                        /* 8c054046  fneg fr0 */
                        fr0 = -fr0;
                        /* 8c054048  fmov.s fr0,@(r0,r15) */
                        wrf32(r0 + r15, fr0);
                    }
                    /* 8c05404a  mova @(0x8c054064),r0 */
                    /* 8c05404c  fmov.s @r0,fr3 */
                    /* 8c05404e  mov #4,r0 */
                    /* 8c054050  fmov.s @(r0,r15),fr2 */
                    /* 8c054052  fcmp/gt fr3,fr2 */
                    /* 8c054054  bt 0x8c05405a */
                    if (!(rdf32(r15 + 0x4u) > rdf32(0x8c054064u))) {
                        /* 8c054056  bra 0x8c054224; 8c054058  nop */
                        fl_ = 1u;
                        break;
                    }
                    /* 8c05405a  mov #16,r0 */
                    r0 = 0x10u;
                    /* 8c05405c  fldi1 fr4 */
                    fr4 = 1.0f;
                    /* 8c05405e  bra 0x8c05418e; 8c054060  fmov.s fr4,@(r0,r15) */
                    wrf32(r0 + r15, fr4);
                }
                /* 8c05418e  mov r13,r5 */
                /* 8c054190  add #52,r5 */
                r5 = r13 + 52u;
                /* 8c054192  mov r8,r4 */
                /* 8c054194  fmov.s @r4+,fr5 */
                fr5 = rdf32(r8);
                r4 = r8 + 4u;
                /* 8c054196  fmov.s @r5+,fr9 */
                fr9 = rdf32(r5);
                r5 += 4u;
                /* 8c054198  mov #4,r0 */
                /* 8c05419a  fmov.s @r4+,fr7 */
                fr7 = rdf32(r4);
                r4 += 4u;
                /* 8c05419c  fmov.s @r5+,fr8 */
                fr8 = rdf32(r5);
                r5 += 4u;
                /* 8c05419e  fmov.s @(r0,r15),fr10 */
                fr10 = rdf32(r15 + 0x4u);
                /* 8c0541a0  fmov.s @r5,fr4 */
                fr4 = rdf32(r5);
                /* 8c0541a2  fmov.s @r4,fr6 */
                fr6 = rdf32(r4);
                /* 8c0541a4  fmov fr10,fr0 */
                fr0 = fr10;
                /* 8c0541a6  fmac fr0,fr9,fr5 */
                fr5 = sh4_fmac(fr0, fr9, fr5);
                /* 8c0541a8  fmac fr0,fr4,fr6 */
                fr6 = sh4_fmac(fr0, fr4, fr6);
                /* 8c0541aa  fmac fr0,fr8,fr7 */
                fr7 = sh4_fmac(fr0, fr8, fr7);
                /* 8c0541ac  fmov.s fr6,@r4 */
                wrf32(r4, fr6);
                /* 8c0541ae  fmov.s fr7,@-r4 */
                r4 -= 4u;
                wrf32(r4, fr7);
                /* 8c0541b0  fmov.s fr5,@r8 */
                wrf32(r8, fr5);
            } while (0);
            if (fl_ == 1u) {
                fl_ = 0u;
            } else {
                /* 8c0541b2  mov.l @(0x8c0542b8),r11 */
                r11 = 0x8c0fc398u;
                /* 8c0541b4  mov #4,r4 */
                r4 = 0x4u;
                /* 8c0541b6  mov.l @r11,r2 */
                /* 8c0541b8  mov.l @r2,r3 */
                r3 = rd32(rd32(0x8c0fc398u));
                /* 8c0541ba  tst r4,r3 */
                /* 8c0541bc  bt 0x8c054224 */
                if ((r3 & 0x4u) != 0) {
                    /* 8c0541be  mov.l @(0x8c0542c0),r5 */
                    r5 = 0x8c0fc3d8u;
                    /* 8c0541c0  mov.l @(0x8c0542bc),r12 */
                    r12 = 0x8c0612ccu;
                    /* 8c0541c2  jsr @r12; 8c0541c4  mov.l @(12,r15),r4 */
                    r4 = rd32(r15 + 12u);
                    sh4_set_r(11, r11); sh4_set_r(12, r12);
                    a.r[0] = r4;
                    a.r[1] = 0x8c0fc3d8u;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.fr[4] = 0;
                    a.fr[5] = 0;
                    a.fr[6] = 0;
                    r0 = tc_call(0x8c0612ccu, &a);
                    fr0 = u2f(r0);
                    r9 = sh4_r(9);
                    /* 8c0541c6  fmov.s fr0,@-r15 */
                    r15 -= 4u;
                    wrf32(r15, fr0);
                    /* 8c0541c8  jsr @r9; 8c0541ca  mov.l @(16,r15),r4 */
                    r4 = rd32(r15 + 16u);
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
                    r0 = tc_call(r9, &a);
                    fr0 = u2f(r0);
                    r9 = sh4_r(9);
                    /* 8c0541cc  fmov.s @r15+,fr3 */
                    fr3 = rdf32(r15);
                    r15 += 4u;
                    /* 8c0541ce  fldi1 fr2 */
                    fr2 = 1.0f;
                    /* 8c0541d0  fadd fr2,fr2 */
                    /* 8c0541d2  fmul fr0,fr3 */
                    /* 8c0541d4  mov.l @(0x8c0542c0),r4 */
                    /* 8c0541d6  fmul fr2,fr3 */
                    fr3 = (fr3 * fr0) * (fr2 + fr2);
                    /* 8c0541d8  jsr @r9; 8c0541da  fmov.s fr3,@-r15 */
                    r15 -= 4u;
                    wrf32(r15, fr3);
                    a.r[0] = 0x8c0fc3d8u;
                    a.r[1] = r5;
                    a.r[2] = 0;
                    a.fr[0] = fr4;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.fr[4] = 0;
                    a.fr[5] = 0;
                    a.fr[6] = 0;
                    r0 = tc_call(r9, &a);
                    fr0 = u2f(r0);
                    r8 = sh4_r(8); r11 = sh4_r(11); r13 = sh4_r(13);
                    /* 8c0541dc  fmov.s @r15+,fr3 */
                    fr3 = rdf32(r15);
                    r15 += 4u;
                    /* 8c0541de  mov #16,r0 */
                    /* 8c0541e0  fsub fr0,fr3 */
                    /* 8c0541e2  fmov.s @(r0,r15),fr4 */
                    /* 8c0541e4  mova @(0x8c0542b0),r0 */
                    /* 8c0541e6  fmul fr3,fr4 */
                    fr4 = rdf32(r15 + 0x10u) * (fr3 - fr0);
                    /* 8c0541e8  fmov.s @r0,fr3 */
                    /* 8c0541ea  fcmp/gt fr3,fr4 */
                    /* 8c0541ec  bf 0x8c054224 */
                    if (fr4 > rdf32(0x8c0542b0u)) {
                        /* 8c0541ee  mov.l @r11,r2 */
                        r2 = rd32(r11);
                        /* 8c0541f0  mov #40,r0 */
                        /* 8c0541f2  fmov fr4,fr10 */
                        fr10 = fr4;
                        /* 8c0541f4  mov r13,r5 */
                        /* 8c0541f6  fmov.s @(r0,r2),fr5 */
                        fr5 = rdf32(r2 + 0x28u);
                        /* 8c0541f8  add #52,r5 */
                        r5 = r13 + 52u;
                        /* 8c0541fa  mov.l @(8,r15),r4 */
                        r4 = rd32(r15 + 8u);
                        /* 8c0541fc  fmov fr5,fr2 */
                        /* 8c0541fe  fmul fr4,fr2 */
                        fr2 = fr5 * fr4;
                        /* 8c054200  fmov fr5,fr1 */
                        fr1 = fr5;
                        /* 8c054202  fmov.s @r5+,fr8 */
                        fr8 = rdf32(r5);
                        r5 += 4u;
                        /* 8c054204  fmov.s @r4+,fr5 */
                        fr5 = rdf32(r4);
                        r4 += 4u;
                        /* 8c054206  fsub fr2,fr1 */
                        fr1 = fr1 - fr2;
                        /* 8c054208  fmov.s @r5+,fr9 */
                        fr9 = rdf32(r5);
                        r5 += 4u;
                        /* 8c05420a  fmov.s @r4+,fr7 */
                        fr7 = rdf32(r4);
                        r4 += 4u;
                        /* 8c05420c  fmov.s @r4,fr6 */
                        fr6 = rdf32(r4);
                        /* 8c05420e  fadd fr4,fr1 */
                        fr1 = fr1 + fr4;
                        /* 8c054210  fmov.s @r5,fr4 */
                        fr4 = rdf32(r5);
                        /* 8c054212  fdiv fr1,fr10 */
                        fr10 = fr10 / fr1;
                        /* 8c054214  fmov fr10,fr0 */
                        fr0 = fr10;
                        /* 8c054216  fmac fr0,fr4,fr6 */
                        fr6 = sh4_fmac(fr0, fr4, fr6);
                        /* 8c054218  fmac fr0,fr9,fr7 */
                        fr7 = sh4_fmac(fr0, fr9, fr7);
                        /* 8c05421a  fmac fr0,fr8,fr5 */
                        fr5 = sh4_fmac(fr0, fr8, fr5);
                        /* 8c05421c  fmov.s fr6,@r4 */
                        wrf32(r4, fr6);
                        /* 8c05421e  fmov.s fr7,@-r4 */
                        r4 -= 4u;
                        wrf32(r4, fr7);
                        /* 8c054220  mov.l @(8,r15),r3 */
                        r3 = rd32(r15 + 8u);
                        /* 8c054222  fmov.s fr5,@r3 */
                        wrf32(r3, fr5);
                    }
                }
            }
        } else {
            /* 8c05401e  bra 0x8c054224; 8c054020  nop */
        }
        /* 8c054224  mov #112,r0 */
        /* 8c054226  mov.l @(r0,r13),r13 */
        r13 = rd32(r13 + 0x70u);
    }
    /* 8c054230  add #28,r15 */
    r15 += 28u;
    /* 8c054232  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c054234  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c054236  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c054238  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c05423a  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c05423c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c05423e  rts; 8c054240  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
