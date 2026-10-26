#include "tc_rt.h"

void fn_8c08f6b6(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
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
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    fr7 = param_fr7;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c08f6b6  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c08f6b8  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c08f6ba  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c08f6bc  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c08f6be  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c08f6c0  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c08f6c2  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08f6c4  mov.w @(0x8c08f754),r0 */
    /* 8c08f6c6  add r0,r15 */
    r15 += 0xffffff4cu;
    /* 8c08f6c8  mov #16,r0 */
    r0 = 0x10u;
    /* 8c08f6ca  mov r5,r6 */
    /* 8c08f6cc  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c08f6ce  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08f6d0  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c08f6d2  mov #36,r0 */
    r0 = 0x24u;
    /* 8c08f6d4  shlr16 r6 */
    r6 = r5 >> 16;
    /* 8c08f6d6  mov.w @(0x8c08f756),r9 */
    r9 = 0xe1u;
    /* 8c08f6d8  fmov.s fr6,@(r0,r15) */
    wrf32(r0 + r15, fr6);
    /* 8c08f6da  extu.b r6,r10 */
    r10 = r6 & 0xffu;
    /* 8c08f6dc  mov #28,r0 */
    r0 = 0x1cu;
    /* 8c08f6de  mov r5,r13 */
    r13 = r5;
    /* 8c08f6e0  mov r9,r7 */
    r7 = 0xe1u;
    /* 8c08f6e2  cmp/ge r9,r10 */
    t = (s32)r10 >= (s32)0xe1u;
    /* 8c08f6e4  shlr8 r5 */
    r5 >>= 8;
    /* 8c08f6e6  fmov.s fr7,@(r0,r15) */
    wrf32(r0 + r15, fr7);
    /* 8c08f6e8  mov.l r4,@(32,r15) */
    wr32(r15 + 32u, r4);
    /* 8c08f6ea  mov r13,r4 */
    r4 = r13;
    /* 8c08f6ec  bt/s 0x8c08f6fa; 8c08f6ee  add #30,r7 */
    r7 += 30u;
    if (!t) {
        /* 8c08f6f0  mov.w @(0x8c08f758),r0 */
        r0 = 0x94u;
        /* 8c08f6f2  mov r6,r3 */
        /* 8c08f6f4  add #30,r3 */
        r3 = r6 + 30u;
        /* 8c08f6f6  bra 0x8c08f6fe; 8c08f6f8  mov.b r3,@(r0,r15) */
        wr8(r0 + r15, (u8)r3);
    } else {
        /* 8c08f6fa  mov.w @(0x8c08f758),r0 */
        /* 8c08f6fc  mov.b r7,@(r0,r15) */
        wr8(r15 + 0x94u, (u8)r7);
    }
    /* 8c08f6fe  extu.b r5,r11 */
    r11 = r5 & 0xffu;
    /* 8c08f700  cmp/ge r9,r11 */
    t = (s32)r11 >= (s32)r9;
    /* 8c08f702  bt/s 0x8c08f710; 8c08f704  extu.b r4,r12 */
    r12 = r4 & 0xffu;
    if (!t) {
        /* 8c08f706  mov.w @(0x8c08f75a),r0 */
        r0 = 0x98u;
        /* 8c08f708  mov r5,r2 */
        /* 8c08f70a  add #30,r2 */
        r2 = r5 + 30u;
        /* 8c08f70c  bra 0x8c08f714; 8c08f70e  mov.b r2,@(r0,r15) */
        wr8(r0 + r15, (u8)r2);
    } else {
        /* 8c08f710  mov.w @(0x8c08f75a),r0 */
        /* 8c08f712  mov.b r7,@(r0,r15) */
        wr8(r15 + 0x98u, (u8)r7);
    }
    /* 8c08f714  cmp/ge r9,r12 */
    /* 8c08f716  bt 0x8c08f722 */
    if ((s32)r12 < (s32)r9) {
        /* 8c08f718  mov.w @(0x8c08f75c),r0 */
        r0 = 0xa0u;
        /* 8c08f71a  mov r4,r2 */
        /* 8c08f71c  add #30,r2 */
        r2 = r4 + 30u;
        /* 8c08f71e  bra 0x8c08f726; 8c08f720  mov.b r2,@(r0,r15) */
        wr8(r0 + r15, (u8)r2);
    } else {
        /* 8c08f722  mov.w @(0x8c08f75c),r0 */
        /* 8c08f724  mov.b r7,@(r0,r15) */
        wr8(r15 + 0xa0u, (u8)r7);
    }
    /* 8c08f726  mov #50,r9 */
    r9 = 0x32u;
    /* 8c08f728  mov.w @(0x8c08f75e),r8 */
    r8 = 0xceu;
    /* 8c08f72a  cmp/gt r9,r10 */
    t = (s32)r10 > (s32)0x32u;
    /* 8c08f72c  bf/s 0x8c08f736; 8c08f72e  mov #0,r7 */
    r7 = 0x0u;
    if (t) {
        /* 8c08f730  mov r6,r10 */
        r10 = r6;
        /* 8c08f732  bra 0x8c08f738; 8c08f734  add r8,r10 */
        r10 += r8;
    } else {
        /* 8c08f736  mov r7,r10 */
        r10 = r7;
    }
    /* 8c08f738  cmp/gt r9,r11 */
    /* 8c08f73a  bf 0x8c08f744 */
    if ((s32)r11 > (s32)r9) {
        /* 8c08f73c  mov.w @(0x8c08f760),r0 */
        r0 = 0x9cu;
        /* 8c08f73e  add r8,r5 */
        r5 += r8;
        /* 8c08f740  bra 0x8c08f748; 8c08f742  mov.b r5,@(r0,r15) */
        wr8(r0 + r15, (u8)r5);
    } else {
        /* 8c08f744  mov.w @(0x8c08f760),r0 */
        /* 8c08f746  mov.b r7,@(r0,r15) */
        wr8(r15 + 0x9cu, (u8)r7);
    }
    /* 8c08f748  cmp/gt r9,r12 */
    /* 8c08f74a  bf 0x8c08f768 */
    if ((s32)r12 > (s32)r9) {
        /* 8c08f74c  mov.w @(0x8c08f762),r0 */
        r0 = 0x90u;
        /* 8c08f74e  add r8,r4 */
        r4 += r8;
        /* 8c08f750  bra 0x8c08f76c; 8c08f752  mov.b r4,@(r0,r15) */
        wr8(r0 + r15, (u8)r4);
    } else {
        /* 8c08f768  mov.w @(0x8c08f7b6),r0 */
        /* 8c08f76a  mov.b r7,@(r0,r15) */
        wr8(r15 + 0x90u, (u8)r7);
    }
    /* 8c08f76c  mova @(0x8c08f7bc),r0 */
    /* 8c08f76e  mov.l @(0x8c08f7c0),r3 */
    /* 8c08f770  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c08f7bcu);
    /* 8c08f772  mov #16,r0 */
    /* 8c08f774  fmov.s @(r0,r15),fr0 */
    fr0 = rdf32(r15 + 0x10u);
    /* 8c08f776  mov #36,r0 */
    /* 8c08f778  fmov.s @(r0,r15),fr3 */
    /* 8c08f77a  mov #12,r0 */
    /* 8c08f77c  fsub fr0,fr3 */
    /* 8c08f77e  fmov fr3,fr2 */
    /* 8c08f780  fmov fr0,fr3 */
    /* 8c08f782  fmov fr4,fr0 */
    /* 8c08f784  fmac fr0,fr2,fr3 */
    fr3 = sh4_fmac(fr4, ((rdf32(r15 + 0x24u) - fr0)), fr0);
    /* 8c08f786  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    /* 8c08f788  fmov.s @(r0,r15),fr0 */
    fr0 = rdf32(r15 + 0xcu);
    /* 8c08f78a  mov #28,r0 */
    /* 8c08f78c  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x1cu);
    /* 8c08f78e  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08f790  fsub fr0,fr3 */
    /* 8c08f792  fmov fr3,fr2 */
    /* 8c08f794  fmov fr0,fr3 */
    /* 8c08f796  fmov fr4,fr0 */
    /* 8c08f798  fmac fr0,fr2,fr3 */
    fr3 = sh4_fmac(fr4, ((fr3 - fr0)), fr0);
    /* 8c08f79a  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08f79c  mov.l @(32,r15),r2 */
    /* 8c08f79e  tst r3,r2 */
    /* 8c08f7a0  bt 0x8c08f7d0 */
    if ((rd32(r15 + 32u) & 0x00080000u) != 0) {
        /* 8c08f7a2  mov.l @(0x8c08f7c8),r2 */
        /* 8c08f7a4  mov.l @(0x8c08f7c4),r4 */
        /* 8c08f7a6  jsr @r2; 8c08f7a8  nop */
        sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = 0x8c0fc52cu;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = 0;
        r0 = tc_call(0x8c0553fcu, &a);
        r10 = sh4_r(10); r13 = sh4_r(13);
        /* 8c08f7aa  mov.l @(0x8c08f7cc),r9 */
        r9 = 0xff000000u;
        /* 8c08f7ac  mov r13,r8 */
        r8 = r13;
        /* 8c08f7ae  mov.w @(0x8c08f7b8),r0 */
        r0 = 0x8cu;
        /* 8c08f7b0  mov r13,r4 */
        r4 = r13;
        /* 8c08f7b2  bra 0x8c08f7da; 8c08f7b4  mov.l r9,@(r0,r15) */
        wr32(r0 + r15, r9);
    } else {
        /* 8c08f7d0  mov.w @(0x8c08f968),r0 */
        /* 8c08f7d2  mov r13,r8 */
        r8 = r13;
        /* 8c08f7d4  mov r13,r4 */
        r4 = r13;
        /* 8c08f7d6  mov r13,r9 */
        r9 = r13;
        /* 8c08f7d8  mov.l r13,@(r0,r15) */
        wr32(r15 + 0x8cu, r13);
    }
    /* 8c08f7da  mov.l @(0x8c08f97c),r12 */
    r12 = 0x8c0a77a0u;
    /* 8c08f7dc  mov r4,r5 */
    r5 = r4;
    /* 8c08f7de  mov.w @(0x8c08f96a),r0 */
    r0 = 0x88u;
    /* 8c08f7e0  fmov.s @r12,fr3 */
    fr3 = rdf32(0x8c0a77a0u);
    /* 8c08f7e2  mov.w @(0x8c08f96e),r4 */
    /* 8c08f7e4  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08f7e6  mova @(0x8c08f980),r0 */
    /* 8c08f7e8  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c08f980u);
    /* 8c08f7ea  mov #16,r0 */
    /* 8c08f7ec  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x10u);
    /* 8c08f7ee  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08f7f0  mov.w @(0x8c08f96c),r0 */
    r0 = 0x84u;
    /* 8c08f7f2  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c08f7f4  mov.l @(0x8c08f984),r11 */
    r11 = 0xe0000000u;
    /* 8c08f7f6  mov.l @(0x8c08f988),r13 */
    r13 = 0x8c058360u;
    /* 8c08f7f8  mov r11,r6 */
    /* 8c08f7fa  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08f7fc  mov.w @(0x8c08f96c),r0 */
    /* 8c08f7fe  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08f800  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08f802  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0x84u);
    /* 8c08f804  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08f806  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08f808  mov #4,r0 */
    /* 8c08f80a  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c08f80c  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08f80e  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f810  mov.w @(0x8c08f96a),r0 */
    /* 8c08f812  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x88u);
    /* 8c08f814  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08f816  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f818  mov.w @(0x8c08f96e),r4 */
    r4 = 0xa4u;
    /* 8c08f81a  jsr @r13; 8c08f81c  add r15,r4 */
    r4 += r15;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0xe0000000u;
    a.fr[0] = 0;
    r0 = tc_call(0x8c058360u, &a);
    r8 = sh4_r(8); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08f81e  mov.w @(0x8c08f970),r0 */
    r0 = 0x80u;
    /* 8c08f820  mov r11,r6 */
    /* 8c08f822  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08f824  mov r8,r5 */
    /* 8c08f826  mov.w @(0x8c08f96e),r4 */
    /* 8c08f828  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08f82a  mova @(0x8c08f980),r0 */
    /* 8c08f82c  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c08f980u);
    /* 8c08f82e  mov #12,r0 */
    /* 8c08f830  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0xcu);
    /* 8c08f832  mov #104,r0 */
    r0 = 0x68u;
    /* 8c08f834  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08f836  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c08f838  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08f83a  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08f83c  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08f83e  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08f840  fmov.s @r15,fr1 */
    fr1 = rdf32(r15);
    /* 8c08f842  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08f844  mov #104,r0 */
    /* 8c08f846  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x68u);
    /* 8c08f848  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08f84a  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f84c  mov.w @(0x8c08f970),r0 */
    /* 8c08f84e  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x80u);
    /* 8c08f850  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08f852  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f854  mov.w @(0x8c08f96e),r4 */
    r4 = 0xa4u;
    /* 8c08f856  jsr @r13; 8c08f858  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r8;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08f85a  mov.w @(0x8c08f968),r0 */
    /* 8c08f85c  mov r11,r6 */
    /* 8c08f85e  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08f860  mov.l @(r0,r15),r5 */
    r5 = rd32(r15 + 0x8cu);
    /* 8c08f862  mov #124,r0 */
    r0 = 0x7cu;
    /* 8c08f864  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08f866  mova @(0x8c08f98c),r0 */
    /* 8c08f868  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c08f98cu);
    /* 8c08f86a  mov #28,r0 */
    /* 8c08f86c  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x1cu);
    /* 8c08f86e  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08f870  mov.w @(0x8c08f96e),r4 */
    /* 8c08f872  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c08f874  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08f876  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08f878  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08f87a  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08f87c  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08f87e  fmov.s @r15,fr1 */
    fr1 = rdf32(r15);
    /* 8c08f880  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08f882  mov #8,r0 */
    /* 8c08f884  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x8u);
    /* 8c08f886  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08f888  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f88a  mov #124,r0 */
    /* 8c08f88c  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x7cu);
    /* 8c08f88e  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08f890  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f892  mov.w @(0x8c08f96e),r4 */
    r4 = 0xa4u;
    /* 8c08f894  jsr @r13; 8c08f896  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r9 = sh4_r(9); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08f898  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08f89a  mov #120,r0 */
    r0 = 0x78u;
    /* 8c08f89c  mov.w @(0x8c08f96e),r4 */
    /* 8c08f89e  mov r9,r5 */
    /* 8c08f8a0  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08f8a2  mova @(0x8c08f98c),r0 */
    /* 8c08f8a4  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c08f98cu);
    /* 8c08f8a6  mov #36,r0 */
    /* 8c08f8a8  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x24u);
    /* 8c08f8aa  mov #20,r0 */
    r0 = 0x14u;
    /* 8c08f8ac  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08f8ae  mov.l @(0x8c08f990),r8 */
    r8 = 0xf0000000u;
    /* 8c08f8b0  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c08f8b2  mov r8,r6 */
    /* 8c08f8b4  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08f8b6  mov #20,r0 */
    /* 8c08f8b8  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08f8ba  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08f8bc  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0x14u);
    /* 8c08f8be  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08f8c0  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08f8c2  mov #4,r0 */
    /* 8c08f8c4  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c08f8c6  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08f8c8  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f8ca  mov #120,r0 */
    /* 8c08f8cc  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x78u);
    /* 8c08f8ce  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08f8d0  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f8d2  mov.w @(0x8c08f96e),r4 */
    r4 = 0xa4u;
    /* 8c08f8d4  jsr @r13; 8c08f8d6  add r15,r4 */
    r4 += r15;
    sh4_set_r(8, r8);
    a.r[0] = r4;
    a.r[1] = r9;
    a.r[2] = 0xf0000000u;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08f8d8  mov.l @(32,r15),r0 */
    r0 = rd32(r15 + 32u);
    /* 8c08f8da  extu.b r10,r10 */
    /* 8c08f8dc  shll16 r10 */
    r10 = (r10 & 0xffu) << 16;
    /* 8c08f8de  and #0x01,r0 */
    r0 &= 0x01u;
    /* 8c08f8e0  mov.l r0,@(32,r15) */
    wr32(r15 + 32u, r0);
    /* 8c08f8e2  mov.w @(0x8c08f972),r0 */
    /* 8c08f8e4  mov.b @(r0,r15),r9 */
    /* 8c08f8e6  mov.w @(0x8c08f974),r0 */
    /* 8c08f8e8  extu.b r9,r9 */
    r9 = (u32)(s32)(s8)rd8(r15 + 0x94u) & 0xffu;
    /* 8c08f8ea  mov.b @(r0,r15),r3 */
    r3 = (u32)(s32)(s8)rd8(r15 + 0x98u);
    /* 8c08f8ec  shll16 r9 */
    r9 <<= 16;
    /* 8c08f8ee  mov.w @(0x8c08f976),r0 */
    /* 8c08f8f0  extu.b r3,r3 */
    /* 8c08f8f2  shll8 r3 */
    r3 = (r3 & 0xffu) << 8;
    /* 8c08f8f4  or r3,r9 */
    r9 |= r3;
    /* 8c08f8f6  mov.b @(r0,r15),r3 */
    /* 8c08f8f8  mov.w @(0x8c08f978),r0 */
    /* 8c08f8fa  extu.b r3,r3 */
    r3 = (u32)(s32)(s8)rd8(r15 + 0xa0u) & 0xffu;
    /* 8c08f8fc  mov.b @(r0,r15),r2 */
    r2 = (u32)(s32)(s8)rd8(r15 + 0x9cu);
    /* 8c08f8fe  or r3,r9 */
    r9 |= r3;
    /* 8c08f900  mov.w @(0x8c08f97a),r0 */
    /* 8c08f902  extu.b r2,r2 */
    r2 = r2 & 0xffu;
    /* 8c08f904  mov.l @(0x8c08f994),r3 */
    r3 = 0xff000000u;
    /* 8c08f906  shll8 r2 */
    r2 <<= 8;
    /* 8c08f908  or r2,r10 */
    r10 |= r2;
    /* 8c08f90a  mov.b @(r0,r15),r2 */
    r2 = (u32)(s32)(s8)rd8(r15 + 0x90u);
    /* 8c08f90c  or r3,r9 */
    r9 |= 0xff000000u;
    /* 8c08f90e  extu.b r2,r2 */
    r2 = r2 & 0xffu;
    /* 8c08f910  or r2,r10 */
    r10 |= r2;
    /* 8c08f912  mov.l @(32,r15),r2 */
    /* 8c08f914  tst r2,r2 */
    t = rd32(r15 + 32u) == 0;
    /* 8c08f916  bt/s 0x8c08f920; 8c08f918  or r3,r10 */
    r10 |= r3;
    if (!t) {
        /* 8c08f91a  mov r9,r4 */
        r4 = r9;
        /* 8c08f91c  mov r10,r9 */
        r9 = r10;
        /* 8c08f91e  mov r4,r10 */
        r10 = r4;
    }
    /* 8c08f920  mov #16,r0 */
    /* 8c08f922  fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c08f924  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x10u);
    /* 8c08f926  mov #16,r0 */
    r0 = 0x10u;
    /* 8c08f928  mov.w @(0x8c08f96e),r4 */
    /* 8c08f92a  mov r9,r5 */
    r5 = r9;
    /* 8c08f92c  fadd fr4,fr3 */
    fr3 = fr3 + fr4;
    /* 8c08f92e  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08f930  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08f932  mov #12,r0 */
    /* 8c08f934  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0xcu);
    /* 8c08f936  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08f938  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08f93a  fadd fr4,fr2 */
    fr2 = fr2 + fr4;
    /* 8c08f93c  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08f93e  mov #84,r0 */
    r0 = 0x54u;
    /* 8c08f940  fmov.s @r12,fr1 */
    fr1 = rdf32(r12);
    /* 8c08f942  fmov.s fr1,@(r0,r15) */
    wrf32(r0 + r15, fr1);
    /* 8c08f944  mov #80,r0 */
    r0 = 0x50u;
    /* 8c08f946  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08f948  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08f94a  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08f94c  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c08f94e  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f950  mov #80,r0 */
    /* 8c08f952  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x50u);
    /* 8c08f954  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08f956  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08f958  mov #84,r0 */
    /* 8c08f95a  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x54u);
    /* 8c08f95c  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08f95e  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08f960  mov.w @(0x8c08f96e),r4 */
    r4 = 0xa4u;
    /* 8c08f962  mov r11,r6 */
    r6 = r11;
    /* 8c08f964  bra 0x8c08f998; 8c08f966  add r15,r4 */
    r4 += r15;
    /* 8c08f998  jsr @r13; 8c08f99a  nop */
    sh4_set_r(9, r9); sh4_set_r(10, r10);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = fr4;
    r0 = tc_call(r13, &a);
    r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08f99c  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08f99e  mov #68,r0 */
    r0 = 0x44u;
    /* 8c08f9a0  mov.w @(0x8c08fb68),r4 */
    /* 8c08f9a2  mov r11,r6 */
    /* 8c08f9a4  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08f9a6  mov #12,r0 */
    /* 8c08f9a8  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c08f9aa  fadd fr3,fr3 */
    fr3 = fr3 + fr3;
    /* 8c08f9ac  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0xcu);
    /* 8c08f9ae  mov #24,r0 */
    r0 = 0x18u;
    /* 8c08f9b0  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08f9b2  mov r9,r5 */
    /* 8c08f9b4  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c08f9b6  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08f9b8  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08f9ba  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08f9bc  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08f9be  fmov.s @r15,fr1 */
    fr1 = rdf32(r15);
    /* 8c08f9c0  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08f9c2  mov #24,r0 */
    /* 8c08f9c4  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x18u);
    /* 8c08f9c6  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08f9c8  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f9ca  mov #68,r0 */
    /* 8c08f9cc  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x44u);
    /* 8c08f9ce  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08f9d0  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f9d2  mov.w @(0x8c08fb68),r4 */
    r4 = 0xa4u;
    /* 8c08f9d4  jsr @r13; 8c08f9d6  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r9;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08f9d8  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08f9da  mov #116,r0 */
    r0 = 0x74u;
    /* 8c08f9dc  mov.w @(0x8c08fb68),r4 */
    /* 8c08f9de  mov r11,r6 */
    /* 8c08f9e0  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08f9e2  mov #16,r0 */
    /* 8c08f9e4  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x10u);
    /* 8c08f9e6  mov #112,r0 */
    r0 = 0x70u;
    /* 8c08f9e8  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08f9ea  mov r9,r5 */
    /* 8c08f9ec  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08f9ee  mov #112,r0 */
    /* 8c08f9f0  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08f9f2  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08f9f4  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x70u);
    /* 8c08f9f6  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08f9f8  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08f9fa  mov #4,r0 */
    /* 8c08f9fc  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c08f9fe  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fa00  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fa02  mov #116,r0 */
    /* 8c08fa04  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x74u);
    /* 8c08fa06  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fa08  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fa0a  mov.w @(0x8c08fb68),r4 */
    r4 = 0xa4u;
    /* 8c08fa0c  jsr @r13; 8c08fa0e  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r9;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fa10  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08fa12  mov #108,r0 */
    r0 = 0x6cu;
    /* 8c08fa14  mov.w @(0x8c08fb68),r4 */
    /* 8c08fa16  mov r11,r6 */
    /* 8c08fa18  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fa1a  mov #16,r0 */
    /* 8c08fa1c  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c08fa1e  fadd fr3,fr3 */
    fr3 = fr3 + fr3;
    /* 8c08fa20  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x10u);
    /* 8c08fa22  mov #52,r0 */
    r0 = 0x34u;
    /* 8c08fa24  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08fa26  mov r9,r5 */
    /* 8c08fa28  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c08fa2a  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08fa2c  mov #52,r0 */
    /* 8c08fa2e  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08fa30  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08fa32  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0x34u);
    /* 8c08fa34  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fa36  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08fa38  mov #4,r0 */
    /* 8c08fa3a  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c08fa3c  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fa3e  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fa40  mov #108,r0 */
    /* 8c08fa42  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x6cu);
    /* 8c08fa44  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fa46  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fa48  mov.w @(0x8c08fb68),r4 */
    r4 = 0xa4u;
    /* 8c08fa4a  jsr @r13; 8c08fa4c  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r9;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fa4e  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08fa50  mov #72,r0 */
    r0 = 0x48u;
    /* 8c08fa52  mov.w @(0x8c08fb68),r4 */
    /* 8c08fa54  mov r11,r6 */
    /* 8c08fa56  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fa58  mov #28,r0 */
    /* 8c08fa5a  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x1cu);
    /* 8c08fa5c  mov #76,r0 */
    r0 = 0x4cu;
    /* 8c08fa5e  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08fa60  mov r9,r5 */
    /* 8c08fa62  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fa64  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fa66  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08fa68  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08fa6a  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c08fa6c  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fa6e  mov #76,r0 */
    /* 8c08fa70  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4cu);
    /* 8c08fa72  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fa74  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fa76  mov #72,r0 */
    /* 8c08fa78  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x48u);
    /* 8c08fa7a  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fa7c  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fa7e  mov.w @(0x8c08fb68),r4 */
    r4 = 0xa4u;
    /* 8c08fa80  jsr @r13; 8c08fa82  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r9;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r8 = sh4_r(8); r9 = sh4_r(9); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fa84  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08fa86  mov #100,r0 */
    r0 = 0x64u;
    /* 8c08fa88  mov.w @(0x8c08fb68),r4 */
    /* 8c08fa8a  mov r8,r6 */
    /* 8c08fa8c  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fa8e  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fa90  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08fa92  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08fa94  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08fa96  mov r9,r5 */
    /* 8c08fa98  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c08fa9a  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fa9c  mov #8,r0 */
    /* 8c08fa9e  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c08faa0  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08faa2  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08faa4  mov #100,r0 */
    /* 8c08faa6  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x64u);
    /* 8c08faa8  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08faaa  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08faac  mov.w @(0x8c08fb68),r4 */
    r4 = 0xa4u;
    /* 8c08faae  jsr @r13; 8c08fab0  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r9;
    a.r[2] = r8;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fab2  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08fab4  mov #92,r0 */
    r0 = 0x5cu;
    /* 8c08fab6  mov.w @(0x8c08fb68),r4 */
    /* 8c08fab8  mov r11,r6 */
    /* 8c08faba  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fabc  mov #28,r0 */
    /* 8c08fabe  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x1cu);
    /* 8c08fac0  mov #88,r0 */
    r0 = 0x58u;
    /* 8c08fac2  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08fac4  mov r10,r5 */
    /* 8c08fac6  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fac8  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08faca  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08facc  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08face  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c08fad0  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fad2  mov #88,r0 */
    /* 8c08fad4  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x58u);
    /* 8c08fad6  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fad8  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fada  mov #92,r0 */
    /* 8c08fadc  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x5cu);
    /* 8c08fade  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fae0  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fae2  mov.w @(0x8c08fb68),r4 */
    r4 = 0xa4u;
    /* 8c08fae4  jsr @r13; 8c08fae6  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r10;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fae8  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08faea  mov #56,r0 */
    r0 = 0x38u;
    /* 8c08faec  mov.w @(0x8c08fb68),r4 */
    /* 8c08faee  mov r11,r6 */
    /* 8c08faf0  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08faf2  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08faf4  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08faf6  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08faf8  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08fafa  mov r10,r5 */
    /* 8c08fafc  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c08fafe  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fb00  mov #8,r0 */
    /* 8c08fb02  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x8u);
    /* 8c08fb04  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fb06  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fb08  mov #56,r0 */
    /* 8c08fb0a  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x38u);
    /* 8c08fb0c  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fb0e  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fb10  mov.w @(0x8c08fb68),r4 */
    r4 = 0xa4u;
    /* 8c08fb12  jsr @r13; 8c08fb14  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r10;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fb16  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08fb18  mov #60,r0 */
    r0 = 0x3cu;
    /* 8c08fb1a  mov.w @(0x8c08fb68),r4 */
    /* 8c08fb1c  mov r11,r6 */
    /* 8c08fb1e  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fb20  mov #36,r0 */
    /* 8c08fb22  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x24u);
    /* 8c08fb24  mov #64,r0 */
    r0 = 0x40u;
    /* 8c08fb26  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08fb28  mov r10,r5 */
    /* 8c08fb2a  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fb2c  mov #64,r0 */
    /* 8c08fb2e  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08fb30  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08fb32  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x40u);
    /* 8c08fb34  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fb36  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fb38  mov #4,r0 */
    /* 8c08fb3a  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c08fb3c  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fb3e  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fb40  mov #60,r0 */
    /* 8c08fb42  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x3cu);
    /* 8c08fb44  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fb46  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fb48  mov.w @(0x8c08fb68),r4 */
    r4 = 0xa4u;
    /* 8c08fb4a  jsr @r13; 8c08fb4c  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r10;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fb4e  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08fb50  mov #44,r0 */
    r0 = 0x2cu;
    /* 8c08fb52  mov.w @(0x8c08fb68),r4 */
    /* 8c08fb54  mov r10,r5 */
    r5 = r10;
    /* 8c08fb56  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fb58  mov #20,r0 */
    /* 8c08fb5a  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08fb5c  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08fb5e  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08fb60  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x14u);
    /* 8c08fb62  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fb64  bra 0x8c08fb6a; 8c08fb66  nop */
    /* 8c08fb6a  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fb6c  mov #4,r0 */
    /* 8c08fb6e  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c08fb70  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fb72  mov r11,r6 */
    /* 8c08fb74  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fb76  mov #44,r0 */
    /* 8c08fb78  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x2cu);
    /* 8c08fb7a  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fb7c  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fb7e  mov.w @(0x8c08fbfc),r4 */
    r4 = 0xa4u;
    /* 8c08fb80  jsr @r13; 8c08fb82  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fb84  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08fb86  mov #40,r0 */
    r0 = 0x28u;
    /* 8c08fb88  mov.w @(0x8c08fbfc),r4 */
    /* 8c08fb8a  mov r11,r6 */
    /* 8c08fb8c  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fb8e  mov #12,r0 */
    /* 8c08fb90  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0xcu);
    /* 8c08fb92  mov #48,r0 */
    r0 = 0x30u;
    /* 8c08fb94  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08fb96  mov r10,r5 */
    /* 8c08fb98  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fb9a  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fb9c  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08fb9e  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08fba0  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c08fba2  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fba4  mov #48,r0 */
    /* 8c08fba6  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x30u);
    /* 8c08fba8  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fbaa  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fbac  mov #40,r0 */
    /* 8c08fbae  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x28u);
    /* 8c08fbb0  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fbb2  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fbb4  mov.w @(0x8c08fbfc),r4 */
    r4 = 0xa4u;
    /* 8c08fbb6  jsr @r13; 8c08fbb8  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r10;
    a.r[2] = r11;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    r8 = sh4_r(8); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fbba  fmov.s @r12,fr3 */
    fr3 = rdf32(r12);
    /* 8c08fbbc  mov #96,r0 */
    r0 = 0x60u;
    /* 8c08fbbe  mov.w @(0x8c08fbfc),r4 */
    /* 8c08fbc0  mov r8,r6 */
    /* 8c08fbc2  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fbc4  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fbc6  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c08fbc8  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c08fbca  fmov.s fr3,@r4 */
    wrf32(r4, fr3);
    /* 8c08fbcc  mov r10,r5 */
    /* 8c08fbce  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c08fbd0  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fbd2  mov #24,r0 */
    /* 8c08fbd4  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x18u);
    /* 8c08fbd6  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fbd8  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fbda  mov #96,r0 */
    /* 8c08fbdc  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x60u);
    /* 8c08fbde  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fbe0  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c08fbe2  mov.w @(0x8c08fbfc),r4 */
    r4 = 0xa4u;
    /* 8c08fbe4  jsr @r13; 8c08fbe6  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r10;
    a.r[2] = r8;
    a.fr[0] = 0;
    r0 = tc_call(r13, &a);
    /* 8c08fbe8  mov.w @(0x8c08fbfe),r1 */
    /* 8c08fbea  add r1,r15 */
    r15 += 0xb4u;
    /* 8c08fbec  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08fbee  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c08fbf0  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c08fbf2  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c08fbf4  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c08fbf6  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c08fbf8  rts; 8c08fbfa  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
