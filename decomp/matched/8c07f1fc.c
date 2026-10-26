#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c07f1fc(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r7; (void)r15; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c07f1fc  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c07f1fe  add #-40,r15 */
    r15 -= 40u;
    /* 8c07f200  mov #4,r0 */
    r0 = 0x4u;
    /* 8c07f202  mov.l @(0x8c07f3ec),r3 */
    /* 8c07f204  mov.l r4,@(20,r15) */
    wr32(r15 + 20u, r4);
    /* 8c07f206  mov.l r5,@(12,r15) */
    wr32(r15 + 12u, r5);
    /* 8c07f208  mov.l r6,@(24,r15) */
    wr32(r15 + 24u, r6);
    /* 8c07f20a  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c07f20c  mov #16,r0 */
    r0 = 0x10u;
    /* 8c07f20e  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c07f210  jsr @r3; 8c07f212  mov.l @(24,r15),r4 */
    r4 = rd32(r15 + 24u);
    a.r[0] = r4;
    a.r[1] = 0;
    r0 = tc_call(0x8c063588u, &a);
    /* 8c07f214  mov.l @(0x8c07f3f0),r3 */
    /* 8c07f216  jsr @r3; 8c07f218  mov.l @(12,r15),r4 */
    r4 = rd32(r15 + 12u);
    a.r[0] = r4;
    a.r[1] = 0;
    r0 = tc_call(0x8c063606u, &a);
    /* 8c07f21a  mov.l @(0x8c07f3f8),r2 */
    /* 8c07f21c  jsr @r2; 8c07f21e  nop */
    a.r[0] = 0;
    a.r[1] = 0;
    r0 = tc_call(0x8c061208u, &a);
    fr0 = u2f(r0);
    /* 8c07f220  mov r15,r7 */
    /* 8c07f222  add #28,r7 */
    r7 = r15 + 28u;
    /* 8c07f224  mov r7,r5 */
    /* 8c07f226  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c07f228  mov.l @(0x8c07f3f4),r2 */
    /* 8c07f22a  fmov.s fr0,@r15 */
    wrf32(r15, fr0);
    /* 8c07f22c  mov.l @(20,r15),r4 */
    r4 = rd32(r15 + 20u);
    /* 8c07f22e  mov.l @(12,r15),r6 */
    r6 = rd32(r15 + 12u);
    /* 8c07f230  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c07f232  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c07f234  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c07f236  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c07f238  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c07f23a  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c07f23c  mov r15,r4 */
    r4 = r15;
    /* 8c07f23e  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c07f240  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c07f242  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c07f244  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c07f246  fmov.s fr8,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr8);
    /* 8c07f248  fmov.s fr9,@r7 */
    wrf32(r7, fr9);
    /* 8c07f24a  jsr @r2; 8c07f24c  add #28,r4 */
    r4 += 28u;
    a.r[0] = r4;
    a.r[1] = r5;
    r0 = tc_call(0x8c061270u, &a);
    fr0 = u2f(r0);
    /* 8c07f24e  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c07f250  fmov fr0,fr4 */
    fr4 = fr0;
    /* 8c07f252  fcmp/gt fr4,fr3 */
    /* 8c07f254  bt 0x8c07f25c */
    /* 8c07f256  fmov.s @r15,fr2 */
    /* 8c07f258  fcmp/gt fr2,fr4 */
    /* 8c07f25a  bf 0x8c07f264 */
    if (fr3 > fr4 || fr4 > rdf32(r15)) {
        /* 8c07f25c  add #40,r15 */
        r15 += 40u;
        /* 8c07f25e  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c07f260  rts; 8c07f262  mov #0,r0 */
        r0 = 0x0u;
        return r0;
    }
    /* 8c07f264  mov #4,r0 */
    /* 8c07f266  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c07f268  fmov.s @(r0,r15),fr0 */
    fr0 = rdf32(r15 + 0x4u);
    /* 8c07f26a  mov #16,r0 */
    /* 8c07f26c  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x10u);
    /* 8c07f26e  mov #8,r0 */
    r0 = 0x8u;
    /* 8c07f270  mov.l @(0x8c07f3fc),r3 */
    /* 8c07f272  mov r15,r4 */
    r4 = r15;
    /* 8c07f274  fsub fr0,fr3 */
    /* 8c07f276  fmul fr2,fr0 */
    /* 8c07f278  fmov fr3,fr1 */
    /* 8c07f27a  fmov fr0,fr3 */
    /* 8c07f27c  fmov fr4,fr0 */
    /* 8c07f27e  fmac fr0,fr1,fr3 */
    fr3 = sh4_fmac(fr4, (fr3 - fr0), (fr0 * fr2));
    /* 8c07f280  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c07f282  jsr @r3; 8c07f284  add #28,r4 */
    r4 += 28u;
    a.r[0] = r4;
    a.r[1] = r5;
    r0 = tc_call(0x8c061210u, &a);
    /* 8c07f286  mov.l @(0x8c07f3f8),r2 */
    /* 8c07f288  jsr @r2; 8c07f28a  nop */
    a.r[0] = r4;
    a.r[1] = r5;
    r0 = tc_call(0x8c061208u, &a);
    fr0 = u2f(r0);
    /* 8c07f28c  mov #8,r0 */
    /* 8c07f28e  fmov.s @r15,fr3 */
    fr3 = rdf32(r15);
    /* 8c07f290  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0x8u);
    /* 8c07f292  fmov fr0,fr2 */
    /* 8c07f294  fmul fr3,fr2 */
    /* 8c07f296  fmov fr1,fr0 */
    /* 8c07f298  fmul fr1,fr0 */
    /* 8c07f29a  fcmp/gt fr0,fr2 */
    /* 8c07f29c  movt r0 */
    /* 8c07f29e  xor #0x01,r0 */
    r0 = (u32)(((fr0 * fr3) > (fr1 * fr1))) ^ 0x01u;
    /* 8c07f2a0  add #40,r15 */
    r15 += 40u;
    /* 8c07f2a2  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c07f2a4  rts; 8c07f2a6  nop */
    return r0;
}
