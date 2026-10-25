#include "tc_rt.h"

void fn_8c074f18(s32 param_r4, s32 param_r5, s32 param_r6, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r15; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4;
    /* 8c074f18  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c074f1a  add #-16,r15 */
    r15 -= 16u;
    /* 8c074f1c  mov #12,r0 */
    r0 = 0xcu;
    /* 8c074f1e  mov.l r4,@r15 */
    wr32(r15, r4);
    /* 8c074f20  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c074f22  mov.l r6,@(8,r15) */
    wr32(r15 + 8u, r6);
    /* 8c074f24  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c074f26  mov.l @(8,r15),r6 */
    r6 = rd32(r15 + 8u);
    /* 8c074f28  mov.l @(4,r15),r5 */
    r5 = rd32(r15 + 4u);
    /* 8c074f2a  bsr 0x8c074e84; 8c074f2c  mov.l @r15,r4 */
    r4 = rd32(r15);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c074e84u, &a);
    /* 8c074f2e  mov.l @(4,r15),r3 */
    r3 = rd32(r15 + 4u);
    /* 8c074f30  mov #32,r0 */
    /* 8c074f32  mov.l @(8,r15),r1 */
    r1 = rd32(r15 + 8u);
    /* 8c074f34  fmov.s @(r0,r3),fr4 */
    fr4 = rdf32(r3 + 0x20u);
    /* 8c074f36  mov #32,r0 */
    /* 8c074f38  fmov.s @(r0,r1),fr3 */
    fr3 = rdf32(r1 + 0x20u);
    /* 8c074f3a  mov #12,r0 */
    /* 8c074f3c  fmov.s @(r0,r15),fr0 */
    fr0 = rdf32(r15 + 0xcu);
    /* 8c074f3e  mov #32,r0 */
    r0 = 0x20u;
    /* 8c074f40  fsub fr4,fr3 */
    fr3 = fr3 - fr4;
    /* 8c074f42  fmov fr4,fr2 */
    fr2 = fr4;
    /* 8c074f44  mov.l @r15,r2 */
    r2 = rd32(r15);
    /* 8c074f46  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, fr3, fr2);
    /* 8c074f48  fmov.s fr2,@(r0,r2) */
    wrf32(r0 + r2, fr2);
    /* 8c074f4a  add #16,r15 */
    r15 += 16u;
    /* 8c074f4c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c074f4e  rts; 8c074f50  nop */
    return;
}
