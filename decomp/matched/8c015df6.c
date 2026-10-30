#include "tc_rt.h"

void fn_8c015df6(u32 param_r5, f32 param_fr4, f32 param_fr5, u32 param_r4)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r15 = 0, pr = 0;
    f32 fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = sh4_r(6);
    r7 = sh4_r(7);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r7; (void)r15; (void)pr; (void)fr4; (void)fr5; (void)fr6;
    /* 8c015df6  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c015df8  add #-12,r15 */
    r15 -= 12u;
    /* 8c015dfa  mov #4,r0 */
    r0 = 0x4u;
    /* 8c015dfc  mov.l @(0x8c015e30),r3 */
    /* 8c015dfe  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c015e00  mov #8,r0 */
    r0 = 0x8u;
    /* 8c015e02  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c015e04  jsr @r3; 8c015e06  mov.l r5,@r15 */
    wr32(r15, r5);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c040e98u, &a);
    r7 = sh4_r(7);
    /* 8c015e08  mov r0,r5 */
    r5 = r0;
    /* 8c015e0a  mova @(0x8c015e4c),r0 */
    /* 8c015e0c  fmov.s @r0,fr6 */
    fr6 = rdf32(0x8c015e4cu);
    /* 8c015e0e  mov #8,r0 */
    /* 8c015e10  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x8u);
    /* 8c015e12  mov #4,r0 */
    /* 8c015e14  mov.l @(0x8c015e50),r4 */
    r4 = 0x8c0c6c5cu;
    /* 8c015e16  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x4u);
    /* 8c015e18  mov.l @r15,r6 */
    r6 = rd32(r15);
    /* 8c015e1a  add #12,r15 */
    r15 += 12u;
    /* 8c015e1c  bra 0x8c01569c; 8c015e1e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6);
    a.r[0] = 0x8c0c6c5cu;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c01569cu, &a);
    return;
}
