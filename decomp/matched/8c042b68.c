#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }

void fn_8c042b68(f32 param_r4, s32 param_r5, s32 param_r6, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = f2u(param_r4);
    r5 = (u32)param_r5;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4;
    /* 8c042b68  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c042b6a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c042b6c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c042b6e  add #-60,r15 */
    r15 -= 60u;
    /* 8c042b70  mov r15,r3 */
    /* 8c042b72  add #48,r3 */
    r3 = r15 + 48u;
    /* 8c042b74  mov #52,r0 */
    r0 = 0x34u;
    /* 8c042b76  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c042b78  mov.l r4,@(4,r15) */
    wr32(r15 + 4u, r4);
    /* 8c042b7a  mov r15,r4 */
    r4 = r15;
    /* 8c042b7c  mov.l r6,@(8,r15) */
    wr32(r15 + 8u, (u32)param_r6);
    /* 8c042b7e  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c042b80  mov.l @(24,r5),r2 */
    r2 = rd32(r5 + 24u);
    /* 8c042b82  mov.l @(28,r5),r1 */
    r1 = rd32(r5 + 28u);
    /* 8c042b84  mov.l r2,@r3 */
    wr32(r3, r2);
    /* 8c042b86  mov.l r1,@(4,r3) */
    wr32(r3 + 4u, r1);
    /* 8c042b88  mov.l @(32,r5),r2 */
    r2 = rd32(r5 + 32u);
    /* 8c042b8a  mov r15,r5 */
    /* 8c042b8c  add #48,r5 */
    r5 = r15 + 48u;
    /* 8c042b8e  mov.l r2,@(8,r3) */
    wr32(r3 + 8u, r2);
    /* 8c042b90  mov.l @(0x8c042c20),r3 */
    /* 8c042b92  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c042b94  jsr @r3; 8c042b96  add #24,r4 */
    r4 += 24u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = 0;
    r0 = tc_call(0x8c0612f4u, &a);
    /* 8c042b98  mov.l @(8,r15),r2 */
    r2 = rd32(r15 + 8u);
    /* 8c042b9a  mov r15,r3 */
    /* 8c042b9c  add #36,r3 */
    r3 = r15 + 36u;
    /* 8c042b9e  mov r15,r5 */
    /* 8c042ba0  mov.l @(24,r2),r1 */
    r1 = rd32(r2 + 24u);
    /* 8c042ba2  mov r15,r4 */
    r4 = r15;
    /* 8c042ba4  mov.l @(28,r2),r0 */
    r0 = rd32(r2 + 28u);
    /* 8c042ba6  add #36,r5 */
    r5 = r15 + 36u;
    /* 8c042ba8  mov.l r1,@r3 */
    wr32(r3, r1);
    /* 8c042baa  mov.l r0,@(4,r3) */
    wr32(r3 + 4u, r0);
    /* 8c042bac  mov #40,r0 */
    r0 = 0x28u;
    /* 8c042bae  mov.l @(32,r2),r1 */
    r1 = rd32(r2 + 32u);
    /* 8c042bb0  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c042bb2  mov.l r1,@(8,r3) */
    wr32(r3 + 8u, r1);
    /* 8c042bb4  mov.l @(0x8c042c20),r3 */
    /* 8c042bb6  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c042bb8  jsr @r3; 8c042bba  add #12,r4 */
    r4 += 12u;
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = 0;
    r0 = tc_call(0x8c0612f4u, &a);
    /* 8c042bbc  mov.l @(0x8c042c24),r3 */
    /* 8c042bbe  mov #24,r0 */
    r0 = 0x18u;
    /* 8c042bc0  jsr @r3; 8c042bc2  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r0 + r15);
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c067f90u, &a);
    fr0 = u2f(r0);
    /* 8c042bc4  mova @(0x8c042c28),r0 */
    /* 8c042bc6  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c042c28u);
    /* 8c042bc8  mov #32,r0 */
    /* 8c042bca  fmov.s @(r0,r15),fr2 */
    fr2 = rdf32(r15 + 0x20u);
    /* 8c042bcc  fmul fr3,fr0 */
    fr0 = fr0 * fr3;
    /* 8c042bce  fldi0 fr3 */
    /* 8c042bd0  fcmp/gt fr2,fr3 */
    t = (0.0f) > fr2;
    /* 8c042bd2  ftrc fr0,fpul */
    fpul = (u32)sh4_ftrc(fr0);
    /* 8c042bd4  sts fpul,r4 */
    r4 = fpul;
    /* 8c042bd6  bf/s 0x8c042bdc; 8c042bd8  mov r4,r13 */
    r13 = r4;
    if (t) {
        /* 8c042bda  neg r13,r13 */
        r13 = 0u - r13;
    }
    /* 8c042bdc  mov #12,r0 */
    r0 = 0xcu;
    /* 8c042bde  bsr 0x8c0422c4; 8c042be0  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r0 + r15);
    sh4_set_r(13, r13);
    a.r[0] = 0;
    a.r[1] = r5;
    a.fr[0] = fr4;
    r0 = tc_call(0x8c0422c4u, &a);
    r13 = sh4_r(13);
    /* 8c042be2  mov r0,r12 */
    r12 = r0;
    /* 8c042be4  mov #20,r0 */
    /* 8c042be6  fmov.s @(r0,r15),fr2 */
    /* 8c042be8  fldi0 fr3 */
    /* 8c042bea  fcmp/gt fr2,fr3 */
    /* 8c042bec  bf 0x8c042bf0 */
    if ((0.0f) > rdf32(r15 + 0x14u)) {
        /* 8c042bee  neg r12,r12 */
        r12 = 0u - r12;
    }
    /* 8c042bf0  sub r13,r12 */
    r12 -= r13;
    /* 8c042bf2  fmov.s @r15,fr0 */
    /* 8c042bf4  lds r12,fpul */
    /* 8c042bf6  mov.l @(0x8c042c2c),r3 */
    /* 8c042bf8  float fpul,fr3 */
    /* 8c042bfa  lds r13,fpul */
    /* 8c042bfc  float fpul,fr2 */
    /* 8c042bfe  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(rdf32(r15), ((f32)(s32)r12), ((f32)(s32)r13));
    /* 8c042c00  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc(fr2);
    /* 8c042c02  sts fpul,r5 */
    r5 = fpul;
    /* 8c042c04  jsr @r3; 8c042c06  mov.l @(4,r15),r4 */
    r4 = rd32(r15 + 4u);
    sh4_set_r(12, r12);
    a.r[0] = r4;
    a.r[1] = r5;
    a.fr[0] = 0;
    r0 = tc_call(0x8c062ca0u, &a);
    /* 8c042c08  add #60,r15 */
    r15 += 60u;
    /* 8c042c0a  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c042c0c  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c042c0e  rts; 8c042c10  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
