#include "tc_rt.h"

u32 fn_8c01569c(u32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 r0 = 0, r2 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r7 = sh4_r(7);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    fr6 = param_fr6;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r4; (void)r5; (void)r6; (void)r7; (void)r13; (void)r15; (void)t; (void)pr; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c01569c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c01569e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0156a0  add #-20,r15 */
    r15 -= 20u;
    /* 8c0156a2  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0156a4  mov r5,r13 */
    r13 = r5;
    /* 8c0156a6  tst r13,r13 */
    t = r5 == 0;
    /* 8c0156a8  mov.l r4,@r15 */
    wr32(r15, r4);
    /* 8c0156aa  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c0156ac  mov #8,r0 */
    r0 = 0x8u;
    /* 8c0156ae  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c0156b0  mov #16,r0 */
    r0 = 0x10u;
    /* 8c0156b2  fmov.s fr6,@(r0,r15) */
    wrf32(r0 + r15, fr6);
    /* 8c0156b4  bf/s 0x8c0156c2; 8c0156b6  mov.l r6,@(12,r15) */
    wr32(r15 + 12u, r6);
    if (t) {
        /* 8c0156b8  mov #0,r0 */
        r0 = 0x0u;
        /* 8c0156ba  add #20,r15 */
        r15 += 20u;
        /* 8c0156bc  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c0156be  rts; 8c0156c0  mov.l @r15+,r13 */
        r13 = rd32(r15);
        r15 += 4u;
        sh4_set_r(13, r13);
        return r0;
    }
    /* 8c0156c2  bsr 0x8c014e38; 8c0156c4  mov r13,r4 */
    r4 = r13;
    sh4_set_r(4, r4); sh4_set_r(13, r13);
    a.r[0] = r13;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    r0 = tc_call(0x8c014e38u, &a);
    r7 = sh4_r(7); r13 = sh4_r(13);
    /* 8c0156c6  tst r0,r0 */
    /* 8c0156c8  bt 0x8c0156d0 */
    if (r0 != 0) {
        /* 8c0156ca  mov.l @(0x8c015808),r2 */
        r2 = 0x8c0a77a4u;
        /* 8c0156cc  bra 0x8c0156d4; 8c0156ce  fmov.s @r2,fr6 */
        fr6 = rdf32(r2);
    } else {
        /* 8c0156d0  mov.l @(0x8c01580c),r1 */
        /* 8c0156d2  fmov.s @r1,fr6 */
        fr6 = rdf32(0x8c0a77a0u);
    }
    /* 8c0156d4  mov #16,r0 */
    /* 8c0156d6  mov.l @r15,r4 */
    r4 = rd32(r15);
    /* 8c0156d8  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x10u);
    /* 8c0156da  mov #8,r0 */
    /* 8c0156dc  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x8u);
    /* 8c0156de  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0156e0  fsub fr3,fr6 */
    fr6 = fr6 - fr3;
    /* 8c0156e2  fmov.s @(r0,r15),fr4 */
    fr4 = rdf32(r15 + 0x4u);
    /* 8c0156e4  mov.l @(12,r15),r6 */
    r6 = rd32(r15 + 12u);
    /* 8c0156e6  mov r13,r5 */
    r5 = r13;
    /* 8c0156e8  add #20,r15 */
    r15 += 20u;
    /* 8c0156ea  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0156ec  bra 0x8c0152ac; 8c0156ee  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    r0 = tc_call(0x8c0152acu, &a);
    return r0;
}
