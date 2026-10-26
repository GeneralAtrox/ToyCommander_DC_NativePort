#include "tc_rt.h"

void fn_8c048fac(s32 param_2, s32 param_3)
{
    u32 r0 = 0, r1 = 0, r4 = 0, r5 = 0, r6 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r4; (void)r5; (void)r6; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c048fac  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c048fae  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c048fb0  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c048fb2  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c048fb4  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c048fb6  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c048fb8  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c048fba  add #-92,r15 */
    r15 -= 92u;
    /* 8c048fbc  mov r5,r11 */
    /* 8c048fbe  mov #12,r0 */
    /* 8c048fc0  add #36,r11 */
    r11 = r5 + 36u;
    /* 8c048fc2  mov r4,r9 */
    r9 = r4;
    /* 8c048fc4  fmov.s @(r0,r11),fr3 */
    /* 8c048fc6  mov #8,r0 */
    /* 8c048fc8  fmov.s @(r0,r11),fr2 */
    /* 8c048fca  fcmp/gt fr3,fr2 */
    t = rdf32(r11 + 0x8u) > rdf32(r11 + 0xcu);
    /* 8c048fcc  bf/s 0x8c048fd4; 8c048fce  mov r5,r8 */
    r8 = r5;
    if (!t) {
        /* 8c048fd4  mov.w @(0x8c0490f0),r0 */
        /* 8c048fd6  mov #5,r2 */
        /* 8c048fd8  mov.l @(r0,r9),r10 */
        r10 = rd32(r9 + 0x108u);
        /* 8c048fda  add #-8,r0 */
        /* 8c048fdc  mov.l @(r0,r9),r3 */
        /* 8c048fde  mov.l @r3,r1 */
        r1 = rd32(rd32(r9 + 0x100u));
        /* 8c048fe0  cmp/ge r2,r1 */
        /* 8c048fe2  bf 0x8c04905c */
        if ((s32)r1 < (s32)0x5u) {
            /* 8c04905c  mov r15,r5 */
            /* 8c04905e  mov.l @(0x8c0490f8),r3 */
            /* 8c049060  mov r10,r4 */
            r4 = r10;
            /* 8c049062  mov r11,r6 */
            r6 = r11;
            /* 8c049064  add #56,r5 */
            r5 = r15 + 56u;
            /* 8c049066  jsr @r3; 8c049068  add #36,r4 */
            r4 += 36u;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r11;
            a.fr[0] = 0;
            r0 = tc_call(0x8c042d16u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11);
        } else {
            /* 8c048fe4  mov.w @(0x8c0490f0),r0 */
            /* 8c048fe6  mov #1,r4 */
            r4 = 0x1u;
            /* 8c048fe8  mov.l @(r0,r9),r13 */
            r13 = rd32(r9 + 0x108u);
            /* 8c048fea  mov.l @(48,r13),r3 */
            /* 8c048fec  tst r4,r3 */
            t = (rd32(r13 + 48u) & 0x1u) == 0;
            /* 8c048fee  bt/s 0x8c048ffc; 8c048ff0  mov #0,r12 */
            r12 = 0x0u;
            if (!t) {
                /* 8c048ff2  mov.l @(48,r13),r1 */
                r1 = rd32(r13 + 48u);
                /* 8c048ff4  mov #-2,r3 */
                /* 8c048ff6  mov r4,r12 */
                r12 = r4;
                /* 8c048ff8  and r3,r1 */
                r1 &= 0xfffffffeu;
                /* 8c048ffa  mov.l r1,@(48,r13) */
                wr32(r13 + 48u, r1);
            }
            /* 8c048ffc  mov r15,r5 */
            /* 8c048ffe  mov.l @(0x8c0490f8),r3 */
            /* 8c049000  mov r8,r6 */
            /* 8c049002  mov r10,r4 */
            r4 = r10;
            /* 8c049004  add #36,r6 */
            r6 = r8 + 36u;
            /* 8c049006  add #56,r5 */
            r5 = r15 + 56u;
            /* 8c049008  jsr @r3; 8c04900a  add #36,r4 */
            r4 += 36u;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            r0 = tc_call(0x8c042d16u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c04900c  tst r12,r12 */
            /* 8c04900e  bt 0x8c04906a */
            /* 8c049010  mov.l @(52,r13),r3 */
            /* 8c049012  tst r3,r3 */
            /* 8c049014  bt 0x8c04906a */
            if (r12 != 0 && rd32(r13 + 52u) != 0) {
                /* 8c049016  mov r13,r0 */
                /* 8c049018  nop */
                /* 8c04901a  add #48,r0 */
                /* 8c04901c  mov.b @r0,r0 */
                /* 8c04901e  and #0x01,r0 */
                r0 = (u32)(s32)(s8)rd8((r13 + 48u)) & 0x01u;
                /* 8c049020  cmp/eq #1,r0 */
                /* 8c049022  bt 0x8c04906a */
                if (r0 != 0x1u) {
                    /* 8c049024  mov.l @(52,r13),r6 */
                    r6 = rd32(r13 + 52u);
                    /* 8c049026  mov r15,r4 */
                    r4 = r15;
                    /* 8c049028  mov.l @(0x8c0490fc),r3 */
                    /* 8c04902a  mov r13,r5 */
                    /* 8c04902c  add #12,r6 */
                    r6 += 12u;
                    /* 8c04902e  jsr @r3; 8c049030  add #44,r4 */
                    r4 += 44u;
                    a.r[0] = r4;
                    a.r[1] = r13;
                    a.r[2] = r6;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c062d38u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                    /* 8c049032  mov r13,r6 */
                    /* 8c049034  add #36,r6 */
                    r6 = r13 + 36u;
                    /* 8c049036  mov r15,r5 */
                    /* 8c049038  mov r6,r4 */
                    /* 8c04903a  add #44,r5 */
                    r5 = r15 + 44u;
                    /* 8c04903c  fmov.s @r4+,fr6 */
                    fr6 = rdf32(r6);
                    r4 = r6 + 4u;
                    /* 8c04903e  fmov.s @r5+,fr9 */
                    fr9 = rdf32(r5);
                    r5 += 4u;
                    /* 8c049040  fmov.s @r4+,fr7 */
                    fr7 = rdf32(r4);
                    r4 += 4u;
                    /* 8c049042  fmov.s @r5+,fr8 */
                    fr8 = rdf32(r5);
                    r5 += 4u;
                    /* 8c049044  fadd fr9,fr6 */
                    fr6 = fr6 + fr9;
                    /* 8c049046  fmov.s @r4,fr5 */
                    fr5 = rdf32(r4);
                    /* 8c049048  fmov.s @r5,fr4 */
                    fr4 = rdf32(r5);
                    /* 8c04904a  fadd fr8,fr7 */
                    fr7 = fr7 + fr8;
                    /* 8c04904c  fadd fr4,fr5 */
                    fr5 = fr5 + fr4;
                    /* 8c04904e  fmov.s fr5,@r4 */
                    wrf32(r4, fr5);
                    /* 8c049050  fmov.s fr7,@-r4 */
                    r4 -= 4u;
                    wrf32(r4, fr7);
                    /* 8c049052  fmov.s fr6,@r6 */
                    wrf32(r6, fr6);
                    /* 8c049054  mov.l @(48,r13),r0 */
                    /* 8c049056  or #0x01,r0 */
                    r0 = rd32(r13 + 48u) | 0x01u;
                    /* 8c049058  bra 0x8c04906a; 8c04905a  mov.l r0,@(48,r13) */
                    wr32(r13 + 48u, r0);
                }
            }
        }
        /* 8c04906a  mov.l @(4,r8),r0 */
        r0 = rd32(r8 + 4u);
        /* 8c04906c  tst #0x02,r0 */
        /* 8c04906e  bt 0x8c04908c */
        if ((r0 & 0x02u) == 0) {
            /* 8c04908c  tst #0x08,r0 */
            /* 8c04908e  bt 0x8c049110 */
            if ((r0 & 0x08u) == 0) {
                /* 8c049110  mov.l @(4,r8),r0 */
                /* 8c049112  tst #0x10,r0 */
                /* 8c049114  bf 0x8c049120 */
                if ((rd32(r8 + 4u) & 0x10u) == 0) {
                    /* 8c049116  mov.l @(0x8c049240),r3 */
                    /* 8c049118  mov r15,r5 */
                    /* 8c04911a  add #56,r5 */
                    r5 = r15 + 56u;
                    /* 8c04911c  jsr @r3; 8c04911e  mov r10,r4 */
                    r4 = r10;
                    a.r[0] = r10;
                    a.r[1] = r5;
                    a.r[2] = 0;
                    a.fr[0] = 0;
                    r0 = tc_call(0x8c062e1eu, &a);
                    r9 = sh4_r(9); r10 = sh4_r(10);
                }
            } else {
                /* 8c049090  mov #88,r0 */
                /* 8c049092  mov r15,r5 */
                /* 8c049094  fmov.s @(r0,r15),fr6 */
                fr6 = rdf32(r15 + 0x58u);
                /* 8c049096  mov #76,r0 */
                /* 8c049098  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r15 + 0x4cu);
                /* 8c04909a  mov #64,r0 */
                /* 8c04909c  fmov.s @(r0,r15),fr5 */
                fr5 = rdf32(r15 + 0x40u);
                /* 8c04909e  mov #12,r0 */
                /* 8c0490a0  add #44,r5 */
                r5 = r15 + 44u;
                /* 8c0490a2  mov r5,r4 */
                /* 8c0490a4  add #8,r4 */
                r4 = r5 + 8u;
                /* 8c0490a6  fmov.s fr6,@r4 */
                wrf32(r4, fr6);
                /* 8c0490a8  fmov.s fr4,@-r4 */
                r4 -= 4u;
                wrf32(r4, fr4);
                /* 8c0490aa  fmov.s fr5,@r5 */
                wrf32(r5, fr5);
                /* 8c0490ac  fmov.s @(r0,r11),fr3 */
                fr3 = rdf32(r11 + 0xcu);
                /* 8c0490ae  mov #8,r0 */
                /* 8c0490b0  fmov.s @(r0,r11),fr2 */
                fr2 = rdf32(r11 + 0x8u);
                /* 8c0490b2  mov #4,r0 */
                r0 = 0x4u;
                /* 8c0490b4  fdiv fr3,fr2 */
                fr2 = fr2 / fr3;
                /* 8c0490b6  fmov.s fr2,@(r0,r15) */
                wrf32(r0 + r15, fr2);
                /* 8c0490b8  mov #16,r0 */
                /* 8c0490ba  fmov.s @(r0,r11),fr3 */
                fr3 = rdf32(r11 + 0x10u);
                /* 8c0490bc  mov #20,r0 */
                /* 8c0490be  fmov.s fr3,@r15 */
                wrf32(r15, fr3);
                /* 8c0490c0  fmov.s @(r0,r11),fr0 */
                /* 8c0490c2  mova @(0x8c049104),r0 */
                /* 8c0490c4  fmov.s @r15,fr1 */
                /* 8c0490c6  fsub fr3,fr0 */
                /* 8c0490c8  fmov.s @r0,fr3 */
                /* 8c0490ca  fmul fr3,fr1 */
                /* 8c0490cc  fmac fr0,fr2,fr1 */
                fr1 = sh4_fmac((rdf32(r11 + 0x14u) - fr3), fr2, (rdf32(r15) * rdf32(0x8c049104u)));
                /* 8c0490ce  ftrc fr1,fpul */
                fpul = (u32)sh4_ftrc(fr1);
                /* 8c0490d0  sts fpul,r6 */
                r6 = fpul;
                /* 8c0490d2  mov r15,r5 */
                /* 8c0490d4  mov.l @(0x8c049108),r3 */
                /* 8c0490d6  mov r15,r4 */
                r4 = r15;
                /* 8c0490d8  add #44,r5 */
                r5 = r15 + 44u;
                /* 8c0490da  jsr @r3; 8c0490dc  add #8,r4 */
                r4 += 8u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.fr[0] = 0;
                r0 = tc_call(0x8c0630aeu, &a);
                r10 = sh4_r(10);
                /* 8c0490de  mov r15,r5 */
                /* 8c0490e0  mov.l @(0x8c04910c),r2 */
                /* 8c0490e2  mov r15,r6 */
                /* 8c0490e4  add #8,r5 */
                r5 = r15 + 8u;
                /* 8c0490e6  add #56,r6 */
                r6 = r15 + 56u;
                /* 8c0490e8  jsr @r2; 8c0490ea  mov r10,r4 */
                r4 = r10;
                a.r[0] = r10;
                a.r[1] = r5;
                a.r[2] = r6;
                a.fr[0] = 0;
                r0 = tc_call(0x8c06161cu, &a);
                r9 = sh4_r(9); r10 = sh4_r(10);
                /* 8c0490ec  bra 0x8c049120; 8c0490ee  nop */
            }
        } else {
            /* 8c049070  mov #12,r0 */
            /* 8c049072  mov.w @(0x8c0490f4),r5 */
            /* 8c049074  fmov.s @(r0,r11),fr3 */
            fr3 = rdf32(r11 + 0xcu);
            /* 8c049076  mov #8,r0 */
            /* 8c049078  fmov.s @(r0,r11),fr4 */
            fr4 = rdf32(r11 + 0x8u);
            /* 8c04907a  add r11,r5 */
            r5 = 0x84u + r11;
            /* 8c04907c  mov.w @(0x8c0490f2),r6 */
            /* 8c04907e  fdiv fr3,fr4 */
            fr4 = fr4 / fr3;
            /* 8c049080  mov.l @(0x8c049100),r3 */
            /* 8c049082  add r11,r6 */
            r6 = 0xb4u + r11;
            /* 8c049084  jsr @r3; 8c049086  mov r10,r4 */
            r4 = r10;
            a.r[0] = r10;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c063f34u, &a);
            r9 = sh4_r(9); r10 = sh4_r(10);
            /* 8c049088  bra 0x8c049120; 8c04908a  nop */
        }
        /* 8c049120  mov.w @(0x8c049236),r0 */
        /* 8c049122  mov #7,r3 */
        /* 8c049124  mov.l @(r0,r9),r2 */
        /* 8c049126  mov.l @r2,r1 */
        r1 = rd32(rd32(r9 + 0x100u));
        /* 8c049128  cmp/ge r3,r1 */
        /* 8c04912a  bf 0x8c049158 */
        if ((s32)r1 >= (s32)0x7u) {
            /* 8c04912c  mov.w @(0x8c049238),r0 */
            /* 8c04912e  mov.l @(0x8c049244),r2 */
            /* 8c049130  mov.l @(r0,r9),r13 */
            /* 8c049132  add #84,r13 */
            r13 = rd32(r9 + 0x108u) + 84u;
            /* 8c049134  jsr @r2; 8c049136  mov r10,r4 */
            r4 = r10;
            sh4_set_r(13, r13);
            a.r[0] = r10;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            r0 = tc_call(0x8c0635aau, &a);
            r11 = sh4_r(11);
            /* 8c049138  mov.l @(0x8c049248),r3 */
            /* 8c04913a  mov #4,r0 */
            r0 = 0x4u;
            /* 8c04913c  jsr @r3; 8c04913e  fmov.s @(r0,r11),fr4 */
            fr4 = rdf32(r0 + r11);
            a.r[0] = 0;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = fr4;
            r0 = tc_call(0x8c0635e0u, &a);
            r13 = sh4_r(13);
            /* 8c049140  mov.l @(0x8c04924c),r2 */
            /* 8c049142  mov r13,r4 */
            r4 = r13;
            /* 8c049144  jsr @r2; 8c049146  add #84,r4 */
            r4 += 84u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = 0;
            r0 = tc_call(0x8c0635b8u, &a);
            r13 = sh4_r(13);
            /* 8c049148  mov r13,r5 */
            /* 8c04914a  add #108,r5 */
            r5 = r13 + 108u;
            /* 8c04914c  mov r5,r4 */
            /* 8c04914e  add #8,r4 */
            r4 = r5 + 8u;
            /* 8c049150  fldi0 fr4 */
            fr4 = 0.0f;
            /* 8c049152  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c049154  fmov.s fr4,@r4 */
            wrf32(r4, fr4);
            /* 8c049156  fmov.s fr4,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr4);
        }
    } else {
        /* 8c048fd0  bra 0x8c049158; 8c048fd2  nop */
    }
    /* 8c049158  add #92,r15 */
    r15 += 92u;
    /* 8c04915a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04915c  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c04915e  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c049160  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c049162  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c049164  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c049166  rts; 8c049168  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
