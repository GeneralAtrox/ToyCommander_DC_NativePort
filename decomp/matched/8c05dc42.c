#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c05dc42(u32 param_1, u32 param_2, s32 param_3, u32 param_4, u32 param_5)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_5;
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r6 = (u32)param_3;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4;
    /* 8c05dc42  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c05dc44  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c05dc46  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c05dc48  add #-28,r15 */
    r15 -= 28u;
    /* 8c05dc4a  mov r6,r3 */
    /* 8c05dc4c  mov #12,r0 */
    /* 8c05dc4e  mov.l r4,@(8,r15) */
    wr32(r15 + 8u, r4);
    /* 8c05dc50  mov r15,r4 */
    r4 = r15;
    /* 8c05dc52  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c05dc54  mov r7,r12 */
    r12 = param_4;
    /* 8c05dc56  mov.l r6,@r15 */
    wr32(r15, r6);
    /* 8c05dc58  fmov.s @(r0,r3),fr4 */
    fr4 = rdf32(r6 + 0xcu);
    /* 8c05dc5a  mov #12,r0 */
    r0 = 0xcu;
    /* 8c05dc5c  mov.l @(40,r15),r13 */
    r13 = rd32(r15 + 40u);
    /* 8c05dc5e  fmov fr4,fr3 */
    /* 8c05dc60  fmul fr4,fr3 */
    fr3 = fr4 * fr4;
    /* 8c05dc62  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c05dc64  mov.l @(8,r15),r6 */
    r6 = rd32(r15 + 8u);
    /* 8c05dc66  mov.l @r15,r5 */
    r5 = rd32(r15);
    /* 8c05dc68  bsr 0x8c05d5a4; 8c05dc6a  add #16,r4 */
    r4 += 16u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    r0 = tc_call(0x8c05d5a4u, &a);
    /* 8c05dc6c  mov.l @(0x8c05de38),r2 */
    /* 8c05dc6e  mov r15,r4 */
    r4 = r15;
    /* 8c05dc70  jsr @r2; 8c05dc72  add #16,r4 */
    r4 += 16u;
    a.r[0] = r4;
    a.r[1] = 0;
    a.r[2] = 0;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c05dc74  mov #12,r0 */
    /* 8c05dc76  fmov.s @(r0,r15),fr3 */
    /* 8c05dc78  fsub fr0,fr3 */
    fr3 = rdf32(r15 + 0xcu) - fr0;
    /* 8c05dc7a  fmov.s fr3,@r13 */
    wrf32(r13, fr3);
    /* 8c05dc7c  fmov.s @r13,fr2 */
    /* 8c05dc7e  fldi0 fr3 */
    /* 8c05dc80  fcmp/gt fr2,fr3 */
    /* 8c05dc82  bt 0x8c05dc8e */
    if (!((0.0f) > rdf32(r13))) {
        /* 8c05dc84  mov.l @(0x8c05de3c),r3 */
        /* 8c05dc86  fmov.s @r3,fr2 */
        fr2 = rdf32(0x8c0a0ee4u);
        /* 8c05dc88  fmov.s fr2,@r12 */
        wrf32(r12, fr2);
        /* 8c05dc8a  bra 0x8c05dcb6; 8c05dc8c  mov #1,r0 */
        r0 = 0x1u;
    } else {
        /* 8c05dc8e  mov.l @(0x8c05de40),r3 */
        /* 8c05dc90  mov r15,r4 */
        r4 = r15;
        /* 8c05dc92  mov.l @(4,r15),r5 */
        r5 = rd32(r15 + 4u);
        /* 8c05dc94  jsr @r3; 8c05dc96  add #16,r4 */
        r4 += 16u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        r0 = tc_call(0x8c0612ccu, &a);
        fr0 = u2f(r0);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c05dc98  fmov fr0,fr2 */
        /* 8c05dc9a  fldi0 fr3 */
        /* 8c05dc9c  fcmp/gt fr3,fr2 */
        t = fr0 > (0.0f);
        /* 8c05dc9e  bt/s 0x8c05dca6; 8c05dca0  fmov.s fr0,@r12 */
        wrf32(r12, fr0);
        if (!t) {
            /* 8c05dca2  bra 0x8c05dcb6; 8c05dca4  mov #0,r0 */
            r0 = 0x0u;
        } else {
            /* 8c05dca6  fmov.s @r12,fr4 */
            fr4 = rdf32(r12);
            /* 8c05dca8  fmov.s @r13,fr3 */
            /* 8c05dcaa  fmov fr4,fr0 */
            /* 8c05dcac  fmac fr0,fr4,fr3 */
            fr3 = sh4_fmac(fr4, fr4, rdf32(r13));
            /* 8c05dcae  fldi0 fr2 */
            /* 8c05dcb0  fcmp/gt fr2,fr3 */
            t = fr3 > (0.0f);
            /* 8c05dcb2  fmov.s fr3,@r13 */
            wrf32(r13, fr3);
            /* 8c05dcb4  movt r0 */
            r0 = t;
        }
    }
    /* 8c05dcb6  add #28,r15 */
    r15 += 28u;
    /* 8c05dcb8  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c05dcba  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c05dcbc  rts; 8c05dcbe  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
