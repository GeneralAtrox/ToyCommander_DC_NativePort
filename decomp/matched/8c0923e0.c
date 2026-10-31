#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c0923e0(f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r15 = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r15; (void)pr; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c0923e0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0923e2  add #-40,r15 */
    r15 -= 40u;
    /* 8c0923e4  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0923e6  mov.l @(0x8c092478),r3 */
    /* 8c0923e8  mov r15,r4 */
    r4 = r15;
    /* 8c0923ea  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c0923ec  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c0923ee  jsr @r3; 8c0923f0  add #8,r4 */
    r4 += 8u;
    a.r[0] = r4;
    a.rlo[0] = 0;
    r0 = tc_call(0x8c06bd98u, &a);
    /* 8c0923f2  mov.l @(0x8c09247c),r2 */
    /* 8c0923f4  mov.l @(36,r15),r3 */
    r3 = rd32(r15 + 36u);
    /* 8c0923f6  mov.l @r2,r4 */
    r4 = rd32(0x8c0fce3cu);
    /* 8c0923f8  cmp/eq r4,r3 */
    /* 8c0923fa  bf 0x8c092402 */
    if (r3 == r4) {
        /* 8c0923fc  mov.l @(0x8c092480),r3 */
        r3 = 0x8c0fce5cu;
        /* 8c0923fe  bra 0x8c092404; 8c092400  mov.l @r3,r5 */
        r5 = rd32(r3);
    } else {
        /* 8c092402  mov r4,r5 */
        r5 = r4;
    }
    /* 8c092404  mov #4,r0 */
    /* 8c092406  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x4u);
    /* 8c092408  mova @(0x8c092484),r0 */
    /* 8c09240a  fmov.s @r0,fr3 */
    /* 8c09240c  fcmp/gt fr3,fr4 */
    /* 8c09240e  bf 0x8c09241a */
    if (fr4 > rdf32(0x8c092484u)) {
        /* 8c092410  mova @(0x8c092488),r0 */
        /* 8c092412  fmov fr4,fr3 */
        fr3 = fr4;
        /* 8c092414  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c092488u);
        /* 8c092416  bra 0x8c09241c; 8c092418  fadd fr2,fr3 */
        fr3 = fr3 + fr2;
    } else {
        /* 8c09241a  fmov fr4,fr3 */
        fr3 = fr4;
    }
    /* 8c09241c  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc(fr3);
    /* 8c09241e  mov.l @(20,r15),r2 */
    r2 = rd32(r15 + 20u);
    /* 8c092420  mov.l @(0x8c09248c),r3 */
    /* 8c092422  fmov.s @r15,fr3 */
    fr3 = rdf32(r15);
    /* 8c092424  sts fpul,r4 */
    /* 8c092426  mul.l r2,r4 */
    /* 8c092428  sts macl,r4 */
    r4 = (fpul * r2);
    /* 8c09242a  jsr @r3; 8c09242c  mov r4,r0 */
    r0 = r4;
    a.r[0] = 0;
    a.rlo[0] = r4;
    r0 = tc_call(0x8c09ac20u, &a);
    fr0 = u2f(r0);
    /* 8c09242e  mov.l @(0x8c092490),r3 */
    /* 8c092430  jsr @r3; 8c092432  fadd fr3,fr0 */
    fr0 = fr0 + fr3;
    a.r[0] = 0;
    a.rlo[0] = 0;
    r0 = tc_call(0x8c09ac00u, &a);
    /* 8c092434  mov r0,r4 */
    /* 8c092436  shll r4 */
    r4 = r0 << 1;
    /* 8c092438  add r4,r5 */
    r5 += r4;
    /* 8c09243a  mov.l @(0x8c092494),r4 */
    /* 8c09243c  or r5,r4 */
    /* 8c09243e  mov.w @(0x8c092476),r5 */
    /* 8c092440  mov.w @r4,r6 */
    /* 8c092442  extu.w r6,r4 */
    r4 = (u32)(s32)(s16)rd16((0xa5000000u | r5)) & 0xffffu;
    /* 8c092444  mov r4,r0 */
    /* 8c092446  nop */
    /* 8c092448  mov #-8,r3 */
    /* 8c09244a  shad r3,r0 */
    r0 = (0x80000000u) == 0 ? r4 << (0x18u) : (0x18u) == 0 ? (u32)((s32)r4 >> 31) : (u32)((s32)r4 >> (32u - (0x18u)));
    /* 8c09244c  and r5,r0 */
    r0 &= 0xf8u;
    /* 8c09244e  shll16 r0 */
    r0 <<= 16;
    /* 8c092450  mov r0,r2 */
    r2 = r0;
    /* 8c092452  mov r4,r0 */
    r0 = r4;
    /* 8c092454  nop */
    /* 8c092456  shar r0 */
    r0 = (u32)((s32)r0 >> 1);
    /* 8c092458  mov r4,r3 */
    /* 8c09245a  shar r0 */
    r0 = (u32)((s32)r0 >> 1);
    /* 8c09245c  shar r0 */
    r0 = (u32)((s32)r0 >> 1);
    /* 8c09245e  and #0xfc,r0 */
    r0 &= 0xfcu;
    /* 8c092460  shll2 r3 */
    r3 = r4 << 2;
    /* 8c092462  shll8 r0 */
    r0 <<= 8;
    /* 8c092464  shll r3 */
    r3 <<= 1;
    /* 8c092466  or r2,r0 */
    r0 |= r2;
    /* 8c092468  mov.l @(0x8c092498),r2 */
    r2 = 0xff000000u;
    /* 8c09246a  and r5,r3 */
    r3 &= 0xf8u;
    /* 8c09246c  or r3,r0 */
    r0 |= r3;
    /* 8c09246e  add #40,r15 */
    r15 += 40u;
    /* 8c092470  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c092472  rts; 8c092474  or r2,r0 */
    r0 |= r2;
    return r0;
}
