#include "tc_rt.h"

void fn_8c01276c(u32 param_r4, u32 param_r5, s32 param_r6, s32 param_r7, s32 param_6, s32 param_7, f32 param_fr4)
{
    u32 r4 = 0, r12 = 0, r13 = 0, r15 = 0, fpul = 0;
    f32 fr2 = 0.0f, fr4 = 0.0f;
    (void)param_6;
    (void)param_7;
    r4 = (u32)param_r4;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r4; (void)r12; (void)r13; (void)r15; (void)fpul; (void)fr2; (void)fr4;
    /* 8c01276c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c01276e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c012770  mov.l @(8,r15),r13 */
    r13 = rd32(r15 + 8u);
    /* 8c012772  mov.l @(0x8c012790),r3 */
    /* 8c012774  mov.l @(0x8c012794),r12 */
    r12 = 0x00010000u;
    /* 8c012776  sub r6,r13 */
    r13 -= (u32)param_r6;
    /* 8c012778  cmp/gt r3,r13 */
    /* 8c01277a  bf 0x8c012798 */
    if ((s32)r13 > (s32)0x8000u) {
        /* 8c01277c  bra 0x8c0127a0; 8c01277e  sub r12,r13 */
        r13 -= r12;
    } else {
        /* 8c012798  mov.w @(0x8c0127e0),r2 */
        /* 8c01279a  cmp/ge r2,r13 */
        /* 8c01279c  bt 0x8c0127a0 */
        if ((s32)r13 < (s32)0xffff8000u) {
            /* 8c01279e  add r12,r13 */
            r13 += r12;
        }
    }
    /* 8c0127a0  lds r13,fpul */
    /* 8c0127a2  fmov fr4,fr0 */
    /* 8c0127a4  float fpul,fr3 */
    /* 8c0127a6  lds r6,fpul */
    /* 8c0127a8  float fpul,fr2 */
    /* 8c0127aa  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr4, ((f32)(s32)r13), ((f32)(s32)(u32)param_r6));
    /* 8c0127ac  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc(fr2);
    /* 8c0127ae  sts fpul,r3 */
    /* 8c0127b0  mov.l r3,@r4 */
    wr32(r4, fpul);
    /* 8c0127b2  mov.l @(12,r15),r4 */
    /* 8c0127b4  mov.l @(0x8c0127e4),r3 */
    /* 8c0127b6  sub r7,r4 */
    r4 = rd32(r15 + 12u) - (u32)param_r7;
    /* 8c0127b8  cmp/gt r3,r4 */
    /* 8c0127ba  bf 0x8c0127c0 */
    if ((s32)r4 > (s32)0x8000u) {
        /* 8c0127bc  bra 0x8c0127c8; 8c0127be  sub r12,r4 */
        r4 -= r12;
    } else {
        /* 8c0127c0  mov.w @(0x8c0127e0),r2 */
        /* 8c0127c2  cmp/ge r2,r4 */
        /* 8c0127c4  bt 0x8c0127c8 */
        if ((s32)r4 < (s32)0xffff8000u) {
            /* 8c0127c6  add r12,r4 */
            r4 += r12;
        }
    }
    /* 8c0127c8  lds r4,fpul */
    /* 8c0127ca  fmov fr4,fr0 */
    /* 8c0127cc  float fpul,fr3 */
    /* 8c0127ce  lds r7,fpul */
    /* 8c0127d0  float fpul,fr2 */
    /* 8c0127d2  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr4, ((f32)(s32)r4), ((f32)(s32)(u32)param_r7));
    /* 8c0127d4  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc(fr2);
    /* 8c0127d6  sts fpul,r3 */
    /* 8c0127d8  mov.l r3,@r5 */
    wr32(param_r5, fpul);
    /* 8c0127da  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c0127dc  rts; 8c0127de  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
