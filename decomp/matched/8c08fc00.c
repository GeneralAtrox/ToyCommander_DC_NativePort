#include "tc_rt.h"

void fn_8c08fc00(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    u32 r0 = 0, r4 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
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
    (void)r0; (void)r4; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c08fc00  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c08fc02  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c08fc04  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c08fc06  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c08fc08  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c08fc0a  add #-68,r15 */
    r15 -= 68u;
    /* 8c08fc0c  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fc0e  fmov fr4,fr2 */
    fr2 = fr4;
    /* 8c08fc10  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c08fc12  mov #48,r0 */
    r0 = 0x30u;
    /* 8c08fc14  fmov.s fr6,@(r0,r15) */
    wrf32(r0 + r15, fr6);
    /* 8c08fc16  mov #44,r0 */
    r0 = 0x2cu;
    /* 8c08fc18  fmov.s fr7,@(r0,r15) */
    wrf32(r0 + r15, fr7);
    /* 8c08fc1a  mova @(0x8c08fd48),r0 */
    /* 8c08fc1c  fmov.s @r0,fr5 */
    fr5 = rdf32(0x8c08fd48u);
    /* 8c08fc1e  mov #48,r0 */
    /* 8c08fc20  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x30u);
    /* 8c08fc22  mov #8,r0 */
    /* 8c08fc24  fmov fr5,fr0 */
    fr0 = fr5;
    /* 8c08fc26  mov r4,r12 */
    r12 = r4;
    /* 8c08fc28  fsub fr4,fr3 */
    fr3 = fr3 - fr4;
    /* 8c08fc2a  mov.l @(0x8c08fd4c),r13 */
    r13 = 0x8c0a77a0u;
    /* 8c08fc2c  mov r12,r5 */
    /* 8c08fc2e  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, fr3, fr2);
    /* 8c08fc30  fmov.s fr2,@r15 */
    wrf32(r15, fr2);
    /* 8c08fc32  fmov.s @(r0,r15),fr0 */
    fr0 = rdf32(r15 + 0x8u);
    /* 8c08fc34  mov #44,r0 */
    /* 8c08fc36  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x2cu);
    /* 8c08fc38  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fc3a  fsub fr0,fr3 */
    /* 8c08fc3c  fmov fr3,fr1 */
    /* 8c08fc3e  fmov fr0,fr3 */
    /* 8c08fc40  fmov fr5,fr0 */
    /* 8c08fc42  fmac fr0,fr1,fr3 */
    fr3 = sh4_fmac(fr5, ((fr3 - fr0)), fr0);
    /* 8c08fc44  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fc46  mov #16,r0 */
    r0 = 0x10u;
    /* 8c08fc48  fmov.s @r13,fr3 */
    fr3 = rdf32(0x8c0a77a0u);
    /* 8c08fc4a  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fc4c  mova @(0x8c08fd50),r0 */
    /* 8c08fc4e  mov r15,r4 */
    /* 8c08fc50  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c08fd50u);
    /* 8c08fc52  mov #28,r0 */
    r0 = 0x1cu;
    /* 8c08fc54  add #52,r4 */
    r4 = r15 + 52u;
    /* 8c08fc56  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08fc58  fadd fr3,fr4 */
    fr4 = fr4 + fr3;
    /* 8c08fc5a  mov.l @(0x8c08fd54),r10 */
    r10 = 0xe0000000u;
    /* 8c08fc5c  mov.l @(0x8c08fd58),r11 */
    r11 = 0x8c058360u;
    /* 8c08fc5e  mov r10,r6 */
    /* 8c08fc60  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c08fc62  mov #28,r0 */
    /* 8c08fc64  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08fc66  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0x1cu);
    /* 8c08fc68  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fc6a  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08fc6c  mov #4,r0 */
    /* 8c08fc6e  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c08fc70  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fc72  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fc74  mov #16,r0 */
    /* 8c08fc76  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x10u);
    /* 8c08fc78  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fc7a  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fc7c  mov r15,r4 */
    r4 = r15;
    /* 8c08fc7e  jsr @r11; 8c08fc80  add #52,r4 */
    r4 += 52u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r12;
    a.r[2] = 0xe0000000u;
    r0 = tc_call(0x8c058360u, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fc82  fmov.s @r13,fr3 */
    fr3 = rdf32(r13);
    /* 8c08fc84  mov #36,r0 */
    r0 = 0x24u;
    /* 8c08fc86  mov r15,r4 */
    /* 8c08fc88  add #52,r4 */
    r4 = r15 + 52u;
    /* 8c08fc8a  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fc8c  mova @(0x8c08fd50),r0 */
    /* 8c08fc8e  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c08fd50u);
    /* 8c08fc90  mov #8,r0 */
    /* 8c08fc92  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x8u);
    /* 8c08fc94  mov #40,r0 */
    r0 = 0x28u;
    /* 8c08fc96  mov r10,r6 */
    /* 8c08fc98  mov r12,r5 */
    /* 8c08fc9a  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c08fc9c  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08fc9e  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fca0  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08fca2  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08fca4  fmov.s @r15,fr1 */
    fr1 = rdf32(r15);
    /* 8c08fca6  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08fca8  mov #40,r0 */
    /* 8c08fcaa  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x28u);
    /* 8c08fcac  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fcae  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fcb0  mov #36,r0 */
    /* 8c08fcb2  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x24u);
    /* 8c08fcb4  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fcb6  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fcb8  mov r15,r4 */
    r4 = r15;
    /* 8c08fcba  jsr @r11; 8c08fcbc  add #52,r4 */
    r4 += 52u;
    a.r[0] = r4;
    a.r[1] = r12;
    a.r[2] = r10;
    r0 = tc_call(r11, &a);
    r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fcbe  fmov.s @r13,fr3 */
    fr3 = rdf32(r13);
    /* 8c08fcc0  mov #32,r0 */
    r0 = 0x20u;
    /* 8c08fcc2  mov r15,r4 */
    /* 8c08fcc4  add #52,r4 */
    r4 = r15 + 52u;
    /* 8c08fcc6  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fcc8  mova @(0x8c08fd5c),r0 */
    /* 8c08fcca  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c08fd5cu);
    /* 8c08fccc  mov #44,r0 */
    /* 8c08fcce  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x2cu);
    /* 8c08fcd0  mov #20,r0 */
    r0 = 0x14u;
    /* 8c08fcd2  mov r10,r6 */
    /* 8c08fcd4  mov r12,r5 */
    /* 8c08fcd6  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c08fcd8  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08fcda  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fcdc  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08fcde  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08fce0  fmov.s @r15,fr1 */
    fr1 = rdf32(r15);
    /* 8c08fce2  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08fce4  mov #20,r0 */
    /* 8c08fce6  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x14u);
    /* 8c08fce8  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fcea  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fcec  mov #32,r0 */
    /* 8c08fcee  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x20u);
    /* 8c08fcf0  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fcf2  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fcf4  mov r15,r4 */
    r4 = r15;
    /* 8c08fcf6  jsr @r11; 8c08fcf8  add #52,r4 */
    r4 += 52u;
    a.r[0] = r4;
    a.r[1] = r12;
    a.r[2] = r10;
    r0 = tc_call(r11, &a);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c08fcfa  fmov.s @r13,fr3 */
    fr3 = rdf32(r13);
    /* 8c08fcfc  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fcfe  mov r15,r4 */
    /* 8c08fd00  add #52,r4 */
    r4 = r15 + 52u;
    /* 8c08fd02  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c08fd04  mova @(0x8c08fd5c),r0 */
    /* 8c08fd06  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c08fd5cu);
    /* 8c08fd08  mov #48,r0 */
    /* 8c08fd0a  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x30u);
    /* 8c08fd0c  mov #24,r0 */
    r0 = 0x18u;
    /* 8c08fd0e  mov.l @(0x8c08fd60),r6 */
    /* 8c08fd10  mov r12,r5 */
    /* 8c08fd12  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c08fd14  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c08fd16  mov #24,r0 */
    /* 8c08fd18  fldi0 fr2 */
    fr2 = 0.0f;
    /* 8c08fd1a  fmov.s fr2,@r4 */
    wrf32(r4, fr2);
    /* 8c08fd1c  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0x18u);
    /* 8c08fd1e  mov #4,r0 */
    r0 = 0x4u;
    /* 8c08fd20  fmov.s fr1,@(r0,r4) */
    wrf32(r0 + r4, fr1);
    /* 8c08fd22  mov #4,r0 */
    /* 8c08fd24  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x4u);
    /* 8c08fd26  mov #8,r0 */
    r0 = 0x8u;
    /* 8c08fd28  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fd2a  mov #12,r0 */
    /* 8c08fd2c  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0xcu);
    /* 8c08fd2e  mov #12,r0 */
    r0 = 0xcu;
    /* 8c08fd30  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + r4, fr2);
    /* 8c08fd32  mov r15,r4 */
    r4 = r15;
    /* 8c08fd34  jsr @r11; 8c08fd36  add #52,r4 */
    r4 += 52u;
    a.r[0] = r4;
    a.r[1] = r12;
    a.r[2] = 0xf0000000u;
    r0 = tc_call(r11, &a);
    /* 8c08fd38  add #68,r15 */
    r15 += 68u;
    /* 8c08fd3a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c08fd3c  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c08fd3e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c08fd40  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c08fd42  rts; 8c08fd44  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
