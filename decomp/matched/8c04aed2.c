#include "tc_rt.h"

void fn_8c04aed2(s32 param_1)
{
    u32 r0 = 0, r13 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r13; (void)r15; (void)pr; (void)fpul; (void)fr0; (void)fr2; (void)fr3;
    /* 8c04aed2  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04aed4  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04aed6  mov.l @(0x8c04afd8),r3 */
    /* 8c04aed8  jsr @r3; 8c04aeda  mov r4,r13 */
    r13 = (u32)param_1;
    sh4_set_r(13, r13);
    r0 = tc_call(0x8c068220u, &a);
    r13 = sh4_r(13);
    /* 8c04aedc  lds r0,fpul */
    fpul = r0;
    /* 8c04aede  mov #28,r0 */
    /* 8c04aee0  fmov.s @(r0,r13),fr2 */
    fr2 = rdf32(r13 + 0x1cu);
    /* 8c04aee2  mova @(0x8c04afdc),r0 */
    /* 8c04aee4  fmov.s @r0,fr0 */
    fr0 = rdf32(0x8c04afdcu);
    /* 8c04aee6  mov #24,r0 */
    /* 8c04aee8  float fpul,fr3 */
    /* 8c04aeea  fmul fr3,fr2 */
    fr2 = fr2 * ((f32)(s32)fpul);
    /* 8c04aeec  fmov.s @(r0,r13),fr3 */
    fr3 = rdf32(r13 + 0x18u);
    /* 8c04aeee  mov #8,r0 */
    r0 = 0x8u;
    /* 8c04aef0  fmac fr0,fr2,fr3 */
    fr3 = sh4_fmac(fr0, fr2, fr3);
    /* 8c04aef2  fmov.s fr3,@(r0,r13) */
    wrf32(r0 + r13, fr3);
    /* 8c04aef4  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c04aef6  rts; 8c04aef8  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13);
    return;
}
