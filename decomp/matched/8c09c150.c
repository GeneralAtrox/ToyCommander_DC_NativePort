#include "tc_rt.h"

void fn_8c09c150(u32 param_r4)
{
    u32 r0 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, pr = 0;
    f32 fr12 = 0.0f, fr13 = 0.0f, fr14 = 0.0f, fr15 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr12 = sh4_fr(12);
    fr13 = sh4_fr(13);
    fr14 = sh4_fr(14);
    fr15 = sh4_fr(15);
    pr = 0x8cfff000u;
    (void)r0; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)pr; (void)fr12; (void)fr13; (void)fr14; (void)fr15;
    /* 8c09c150  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c09c152  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c09c154  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c09c156  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c09c158  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c09c15a  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c09c15c  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c09c15e  fmov.s fr15,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr15);
    /* 8c09c160  fmov.s fr14,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr14);
    /* 8c09c162  fmov.s fr13,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr13);
    /* 8c09c164  fmov.s fr12,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr12);
    /* 8c09c166  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c09c168  mov.l @(0x8c09c1c8),r3 */
    /* 8c09c16a  jsr @r3; 8c09c16c  nop */
    a.r[0] = param_r4;
    r0 = tc_call(0x8c09dcdeu, &a);
    /* 8c09c16e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c09c170  fmov.s @r15+,fr12 */
    fr12 = rdf32(r15);
    r15 += 4u;
    /* 8c09c172  fmov.s @r15+,fr13 */
    fr13 = rdf32(r15);
    r15 += 4u;
    /* 8c09c174  fmov.s @r15+,fr14 */
    fr14 = rdf32(r15);
    r15 += 4u;
    /* 8c09c176  fmov.s @r15+,fr15 */
    fr15 = rdf32(r15);
    r15 += 4u;
    /* 8c09c178  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c09c17a  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c09c17c  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c09c17e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c09c180  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c09c182  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c09c184  rts; 8c09c186  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
    return;
}
