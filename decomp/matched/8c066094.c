#include "tc_rt.h"

void fn_8c066094(u32 param_2, u32 param_3)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f, fr11 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r12; (void)r13; (void)r15; (void)pr; (void)fpul; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10; (void)fr11;
    /* 8c066094  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c066096  mov r4,r13 */
    r13 = r4;
    /* 8c066098  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c06609a  mov r5,r12 */
    r12 = r5;
    /* 8c06609c  mov #4,r0 */
    r0 = 0x4u;
    /* 8c06609e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0660a0  mov.l @r13,r3 */
    /* 8c0660a2  mov.l r3,@r12 */
    wr32(r5, rd32(r4));
    /* 8c0660a4  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r4 + 0x4u);
    /* 8c0660a6  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c0660a8  mova @(0x8c0661dc),r0 */
    /* 8c0660aa  mov.l @(8,r13),r3 */
    /* 8c0660ac  mov.l r3,@(8,r12) */
    wr32(r5 + 8u, rd32(r4 + 8u));
    /* 8c0660ae  mov.l @(12,r13),r2 */
    /* 8c0660b0  mov.l r2,@(12,r12) */
    wr32(r5 + 12u, rd32(r4 + 12u));
    /* 8c0660b2  mov.l @(16,r13),r3 */
    /* 8c0660b4  mov.l r3,@(16,r12) */
    wr32(r5 + 16u, rd32(r4 + 16u));
    /* 8c0660b6  mov.l @(20,r13),r2 */
    r2 = rd32(r4 + 20u);
    /* 8c0660b8  fmov.s @r0,fr2 */
    fr2 = rdf32(0x8c0661dcu);
    /* 8c0660ba  mov #20,r0 */
    r0 = 0x14u;
    /* 8c0660bc  lds r2,fpul */
    /* 8c0660be  float fpul,fr3 */
    /* 8c0660c0  fmul fr2,fr3 */
    fr3 = ((f32)(s32)r2) * fr2;
    /* 8c0660c2  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c0660c4  mov.l @(24,r13),r3 */
    /* 8c0660c6  mov.l r3,@(24,r12) */
    wr32(r5 + 24u, rd32(r4 + 24u));
    /* 8c0660c8  mov.l @(28,r13),r2 */
    /* 8c0660ca  mov.l r2,@(28,r12) */
    wr32(r5 + 28u, rd32(r4 + 28u));
    /* 8c0660cc  mov.l @(32,r13),r3 */
    /* 8c0660ce  mov.l r3,@(32,r12) */
    wr32(r5 + 32u, rd32(r4 + 32u));
    /* 8c0660d0  mov.l @(36,r13),r2 */
    r2 = rd32(r4 + 36u);
    /* 8c0660d2  mov.l r2,@(36,r12) */
    wr32(r5 + 36u, r2);
    /* 8c0660d4  mov #40,r0 */
    r0 = 0x28u;
    /* 8c0660d6  mov r12,r5 */
    /* 8c0660d8  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r4 + 0x28u);
    /* 8c0660da  add #64,r5 */
    r5 = r12 + 64u;
    /* 8c0660dc  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c0660de  mov #44,r0 */
    r0 = 0x2cu;
    /* 8c0660e0  mov.l @(44,r13),r3 */
    /* 8c0660e2  lds r3,fpul */
    /* 8c0660e4  float fpul,fr3 */
    /* 8c0660e6  fmul fr2,fr3 */
    fr3 = ((f32)(s32)rd32(r4 + 44u)) * fr2;
    /* 8c0660e8  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c0660ea  mov #48,r0 */
    r0 = 0x30u;
    /* 8c0660ec  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r4 + 0x30u);
    /* 8c0660ee  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c0660f0  mov #52,r0 */
    r0 = 0x34u;
    /* 8c0660f2  mov.l @(52,r13),r3 */
    /* 8c0660f4  lds r3,fpul */
    /* 8c0660f6  mov.l @(0x8c0661e0),r3 */
    /* 8c0660f8  float fpul,fr3 */
    /* 8c0660fa  fmul fr2,fr3 */
    fr3 = ((f32)(s32)rd32(r4 + 52u)) * fr2;
    /* 8c0660fc  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c0660fe  mov #56,r0 */
    r0 = 0x38u;
    /* 8c066100  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r4 + 0x38u);
    /* 8c066102  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c066104  mov #60,r0 */
    r0 = 0x3cu;
    /* 8c066106  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r4 + 0x3cu);
    /* 8c066108  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c06610a  mov #64,r0 */
    r0 = 0x40u;
    /* 8c06610c  jsr @r3; 8c06610e  mov.l @(r0,r13),r4 */
    r4 = rd32(r0 + r13);
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.fr[5] = fr9;
    a.fr[6] = fr10;
    a.fr[7] = fr11;
    a.s[0] = rd32(r15);
    a.s[1] = rd32(r15 + 4u);
    a.s[2] = rd32(r15 + 8u);
    a.s[3] = rd32(r15 + 12u);
    a.s[4] = rd32(r15 + 16u);
    a.s[5] = rd32(r15 + 20u);
    a.s[6] = rd32(r15 + 24u);
    a.s[7] = rd32(r15 + 28u);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    a.rlo[2] = r2;
    a.rlo[3] = 0x8c055094u;
    r0 = tc_call(0x8c055094u, &a);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c066110  mov #68,r0 */
    /* 8c066112  mov.l @(0x8c0661e0),r3 */
    /* 8c066114  mov.l @(r0,r13),r2 */
    r2 = rd32(r13 + 0x44u);
    /* 8c066116  mova @(0x8c0661dc),r0 */
    /* 8c066118  fmov.s @r0,fr2 */
    fr2 = rdf32(0x8c0661dcu);
    /* 8c06611a  mov #76,r0 */
    r0 = 0x4cu;
    /* 8c06611c  lds r2,fpul */
    fpul = r2;
    /* 8c06611e  mov r12,r5 */
    /* 8c066120  add #80,r5 */
    r5 = r12 + 80u;
    /* 8c066122  float fpul,fr3 */
    /* 8c066124  fmul fr2,fr3 */
    fr3 = ((f32)(s32)fpul) * fr2;
    /* 8c066126  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c066128  mov #72,r0 */
    r0 = 0x48u;
    /* 8c06612a  jsr @r3; 8c06612c  mov.l @(r0,r13),r4 */
    r4 = rd32(r0 + r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.fr[5] = fr9;
    a.fr[6] = fr10;
    a.fr[7] = fr11;
    a.s[0] = rd32(r15);
    a.s[1] = rd32(r15 + 4u);
    a.s[2] = rd32(r15 + 8u);
    a.s[3] = rd32(r15 + 12u);
    a.s[4] = rd32(r15 + 16u);
    a.s[5] = rd32(r15 + 20u);
    a.s[6] = rd32(r15 + 24u);
    a.s[7] = rd32(r15 + 28u);
    a.rlo[0] = r0;
    a.rlo[1] = r1;
    a.rlo[2] = r2;
    a.rlo[3] = 0x8c055094u;
    r0 = tc_call(0x8c055094u, &a);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c06612e  mov #76,r0 */
    /* 8c066130  mov.l @(r0,r13),r2 */
    r2 = rd32(r13 + 0x4cu);
    /* 8c066132  mova @(0x8c0661dc),r0 */
    /* 8c066134  fmov.s @r0,fr2 */
    fr2 = rdf32(0x8c0661dcu);
    /* 8c066136  mov #92,r0 */
    r0 = 0x5cu;
    /* 8c066138  lds r2,fpul */
    /* 8c06613a  float fpul,fr3 */
    /* 8c06613c  fmul fr2,fr3 */
    fr3 = ((f32)(s32)r2) * fr2;
    /* 8c06613e  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c066140  mova @(0x8c0661e4),r0 */
    /* 8c066142  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c0661e4u);
    /* 8c066144  mov #80,r0 */
    /* 8c066146  mov.l @(r0,r13),r3 */
    r3 = rd32(r13 + 0x50u);
    /* 8c066148  mov #96,r0 */
    r0 = 0x60u;
    /* 8c06614a  lds r3,fpul */
    /* 8c06614c  float fpul,fr3 */
    /* 8c06614e  fmul fr4,fr3 */
    fr3 = ((f32)(s32)r3) * fr4;
    /* 8c066150  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c066152  mov #84,r0 */
    /* 8c066154  mov.l @(r0,r13),r3 */
    r3 = rd32(r13 + 0x54u);
    /* 8c066156  mov #100,r0 */
    r0 = 0x64u;
    /* 8c066158  lds r3,fpul */
    /* 8c06615a  float fpul,fr3 */
    /* 8c06615c  fmul fr4,fr3 */
    fr3 = ((f32)(s32)r3) * fr4;
    /* 8c06615e  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c066160  mov #88,r0 */
    r0 = 0x58u;
    /* 8c066162  mov.l @(r0,r13),r3 */
    /* 8c066164  tst r3,r3 */
    /* 8c066166  bt 0x8c06617a */
    if (rd32(r13 + 0x58u) != 0) {
        /* 8c066168  mov.l @(r0,r13),r3 */
        r3 = rd32(r0 + r13);
        /* 8c06616a  mova @(0x8c0661e8),r0 */
        /* 8c06616c  fmov.s @r0,fr1 */
        fr1 = rdf32(0x8c0661e8u);
        /* 8c06616e  mov #104,r0 */
        r0 = 0x68u;
        /* 8c066170  lds r3,fpul */
        /* 8c066172  float fpul,fr3 */
        /* 8c066174  fdiv fr3,fr1 */
        fr1 = fr1 / ((f32)(s32)r3);
        /* 8c066176  bra 0x8c066180; 8c066178  fmov.s fr1,@(r0,r12) */
        wrf32(r0 + r12, fr1);
    } else {
        /* 8c06617a  mov #104,r0 */
        r0 = 0x68u;
        /* 8c06617c  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c06617e  fmov.s fr3,@(r0,r12) */
        wrf32(r0 + r12, fr3);
    }
    /* 8c066180  mov #92,r0 */
    /* 8c066182  mov.l @(r0,r13),r3 */
    r3 = rd32(r13 + 0x5cu);
    /* 8c066184  mova @(0x8c0661dc),r0 */
    /* 8c066186  fmov.s @r0,fr2 */
    fr2 = rdf32(0x8c0661dcu);
    /* 8c066188  mov #108,r0 */
    r0 = 0x6cu;
    /* 8c06618a  lds r3,fpul */
    /* 8c06618c  float fpul,fr3 */
    /* 8c06618e  fmul fr2,fr3 */
    fr3 = ((f32)(s32)r3) * fr2;
    /* 8c066190  fmov.s fr3,@(r0,r12) */
    wrf32(r0 + r12, fr3);
    /* 8c066192  mov.l @r13,r0 */
    r0 = rd32(r13);
    /* 8c066194  tst #0x02,r0 */
    /* 8c066196  bt 0x8c0661ac */
    if ((r0 & 0x02u) != 0) {
        /* 8c066198  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c06619a  mov r12,r4 */
        r4 = r12;
        /* 8c06619c  mov r13,r5 */
        /* 8c06619e  mov.l @(0x8c0661ec),r2 */
        /* 8c0661a0  mov #4,r6 */
        /* 8c0661a2  mov.l @r15+,r12 */
        r12 = rd32(r15);
        r15 += 4u;
        /* 8c0661a4  add #96,r5 */
        r5 = r13 + 96u;
        /* 8c0661a6  add #112,r4 */
        r4 += 112u;
        /* 8c0661a8  jmp @r2; 8c0661aa  mov.l @r15+,r13 */
        r13 = rd32(r15);
        r15 += 4u;
        sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0x4u;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.fr[5] = fr9;
        a.fr[6] = fr10;
        a.fr[7] = fr11;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        a.s[2] = rd32(r15 + 8u);
        a.s[3] = rd32(r15 + 12u);
        a.s[4] = rd32(r15 + 16u);
        a.s[5] = rd32(r15 + 20u);
        a.s[6] = rd32(r15 + 24u);
        a.s[7] = rd32(r15 + 28u);
        a.rlo[0] = r0;
        a.rlo[1] = r1;
        a.rlo[2] = 0x8c04efa8u;
        a.rlo[3] = r3;
        r0 = tc_call(0x8c04efa8u, &a);
        return;
    }
    /* 8c0661ac  mov.l @(0x8c0661f0),r2 */
    r2 = 0x20000000u;
    /* 8c0661ae  and #0x01,r0 */
    r0 &= 0x01u;
    /* 8c0661b0  or r2,r0 */
    r0 |= 0x20000000u;
    /* 8c0661b2  tst r0,r0 */
    /* 8c0661b4  bt 0x8c0661ca */
    if (r0 != 0) {
        /* 8c0661b6  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c0661b8  mov r12,r4 */
        r4 = r12;
        /* 8c0661ba  mov r13,r5 */
        /* 8c0661bc  mov.l @(0x8c0661ec),r1 */
        /* 8c0661be  mov #28,r6 */
        /* 8c0661c0  mov.l @r15+,r12 */
        r12 = rd32(r15);
        r15 += 4u;
        /* 8c0661c2  add #96,r5 */
        r5 = r13 + 96u;
        /* 8c0661c4  add #112,r4 */
        r4 += 112u;
        /* 8c0661c6  jmp @r1; 8c0661c8  mov.l @r15+,r13 */
        r13 = rd32(r15);
        r15 += 4u;
        sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0x1cu;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.fr[3] = fr7;
        a.fr[4] = fr8;
        a.fr[5] = fr9;
        a.fr[6] = fr10;
        a.fr[7] = fr11;
        a.s[0] = rd32(r15);
        a.s[1] = rd32(r15 + 4u);
        a.s[2] = rd32(r15 + 8u);
        a.s[3] = rd32(r15 + 12u);
        a.s[4] = rd32(r15 + 16u);
        a.s[5] = rd32(r15 + 20u);
        a.s[6] = rd32(r15 + 24u);
        a.s[7] = rd32(r15 + 28u);
        a.rlo[0] = r0;
        a.rlo[1] = 0x8c04efa8u;
        a.rlo[2] = r2;
        a.rlo[3] = r3;
        r0 = tc_call(0x8c04efa8u, &a);
        return;
    }
    /* 8c0661ca  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0661cc  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0661ce  rts; 8c0661d0  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
