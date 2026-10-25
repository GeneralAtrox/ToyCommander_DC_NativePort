#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

u32 fn_8c042d16(u32 param_r4, s32 param_r5, s32 param_r6)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, pr = 0, fl_ = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)pr; (void)fl_; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c042d16  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c042d18  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c042d1a  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c042d1c  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c042d1e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c042d20  add #-48,r15 */
    r15 -= 48u;
    /* 8c042d22  mov r6,r13 */
    r13 = r6;
    /* 8c042d24  mov r15,r3 */
    /* 8c042d26  mov.l @(36,r13),r2 */
    r2 = rd32(r6 + 36u);
    /* 8c042d28  mov #4,r0 */
    r0 = 0x4u;
    /* 8c042d2a  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c042d2c  add #36,r3 */
    r3 = r15 + 36u;
    /* 8c042d2e  mov.l @(40,r13),r1 */
    r1 = rd32(r6 + 40u);
    /* 8c042d30  mov r5,r12 */
    r12 = r5;
    /* 8c042d32  mov.l r2,@r3 */
    wr32(r3, r2);
    /* 8c042d34  mov r4,r11 */
    r11 = r4;
    /* 8c042d36  mov.l @(0x8c042e74),r10 */
    r10 = 0x8c0623bcu;
    /* 8c042d38  mov.l r1,@(4,r3) */
    wr32(r3 + 4u, r1);
    /* 8c042d3a  mov.l @(44,r13),r2 */
    /* 8c042d3c  mov.l r2,@(8,r3) */
    wr32(r3 + 8u, rd32(r6 + 44u));
    /* 8c042d3e  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c042d40  mova @(0x8c042e70),r0 */
    /* 8c042d42  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c042e70u);
    /* 8c042d44  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    for (;;) {
        /* 8c042d46  mov r13,r5 */
        /* 8c042d48  mov r13,r6 */
        /* 8c042d4a  fmov.s @r15,fr4 */
        fr4 = rdf32(r15);
        /* 8c042d4c  mov r15,r4 */
        r4 = r15;
        /* 8c042d4e  add #60,r5 */
        r5 = r13 + 60u;
        /* 8c042d50  add #72,r6 */
        r6 = r13 + 72u;
        /* 8c042d52  bsr 0x8c042362; 8c042d54  add #24,r4 */
        r4 += 24u;
        sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042362u, &a);
        r13 = sh4_r(13);
        /* 8c042d56  mov r13,r5 */
        /* 8c042d58  mov r15,r6 */
        /* 8c042d5a  fmov.s @r15,fr4 */
        fr4 = rdf32(r15);
        /* 8c042d5c  mov r15,r4 */
        r4 = r15;
        /* 8c042d5e  add #48,r5 */
        r5 = r13 + 48u;
        /* 8c042d60  add #24,r6 */
        r6 = r15 + 24u;
        /* 8c042d62  bsr 0x8c042362; 8c042d64  add #24,r4 */
        r4 += 24u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042362u, &a);
        r13 = sh4_r(13);
        /* 8c042d66  mov r13,r5 */
        /* 8c042d68  mov r15,r6 */
        /* 8c042d6a  fmov.s @r15,fr4 */
        fr4 = rdf32(r15);
        /* 8c042d6c  mov r15,r4 */
        r4 = r15;
        /* 8c042d6e  add #36,r5 */
        r5 = r13 + 36u;
        /* 8c042d70  add #24,r6 */
        r6 = r15 + 24u;
        /* 8c042d72  bsr 0x8c042362; 8c042d74  add #24,r4 */
        r4 += 24u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042362u, &a);
        /* 8c042d76  mov r15,r5 */
        /* 8c042d78  mov r15,r6 */
        /* 8c042d7a  mov r15,r4 */
        r4 = r15;
        /* 8c042d7c  add #24,r5 */
        r5 = r15 + 24u;
        /* 8c042d7e  add #36,r6 */
        r6 = r15 + 36u;
        /* 8c042d80  bsr 0x8c042324; 8c042d82  add #12,r4 */
        r4 += 12u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042324u, &a);
        /* 8c042d84  mov #4,r0 */
        /* 8c042d86  mov r15,r4 */
        r4 = r15;
        /* 8c042d88  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x4u);
        /* 8c042d8a  mov #8,r0 */
        r0 = 0x8u;
        /* 8c042d8c  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c042d8e  bsr 0x8c042384; 8c042d90  add #12,r4 */
        r4 += 12u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042384u, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c042d92  mov #4,r0 */
        /* 8c042d94  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x4u);
        /* 8c042d96  mov #4,r0 */
        r0 = 0x4u;
        /* 8c042d98  fadd fr0,fr3 */
        fr3 = fr3 + fr0;
        /* 8c042d9a  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        /* 8c042d9c  mov #8,r0 */
        /* 8c042d9e  fmov.s @(r0,r13),fr2 */
        /* 8c042da0  fcmp/gt fr3,fr2 */
        /* 8c042da2  bt 0x8c042e36 */
        if (!(rdf32(r13 + 0x8u) > fr3)) {
            fl_ = 2u;
            break;
        }
        /* 8c042e36  mov r15,r2 */
        /* 8c042e38  add #24,r2 */
        r2 = r15 + 24u;
        /* 8c042e3a  mov.l @(4,r2),r0 */
        r0 = rd32(r2 + 4u);
        /* 8c042e3c  mov r15,r3 */
        /* 8c042e3e  add #36,r3 */
        r3 = r15 + 36u;
        /* 8c042e40  mov.l @r2,r1 */
        /* 8c042e42  mov.l r1,@r3 */
        wr32(r3, rd32(r2));
        /* 8c042e44  mov.l r0,@(4,r3) */
        wr32(r3 + 4u, r0);
        /* 8c042e46  mova @(0x8c042e70),r0 */
        /* 8c042e48  mov.l @(8,r2),r1 */
        /* 8c042e4a  mov.l r1,@(8,r3) */
        wr32(r3 + 8u, rd32(r2 + 8u));
        /* 8c042e4c  fmov.s @r0,fr3 */
        /* 8c042e4e  mova @(0x8c042e7c),r0 */
        /* 8c042e50  fmov.s @r15,fr2 */
        /* 8c042e52  fadd fr3,fr2 */
        fr2 = rdf32(r15) + rdf32(0x8c042e70u);
        /* 8c042e54  fmov.s fr2,@r15 */
        wrf32(r15, fr2);
        /* 8c042e56  fmov.s @r0,fr1 */
        /* 8c042e58  fcmp/gt fr2,fr1 */
        /* 8c042e5a  bf 0x8c042e60 */
        if (!(rdf32(0x8c042e7cu) > fr2)) {
            fl_ = 1u;
            break;
        }
        /* 8c042e5c  bra 0x8c042d46; 8c042e5e  nop */
    }
    do {
        if (fl_ == 2u) {
            fl_ = 0u;
        } else if (fl_ == 1u) {
            fl_ = 0u;
            break;
        }
        /* 8c042da4  mov #8,r0 */
        /* 8c042da6  fldi1 fr0 */
        fr0 = 1.0f;
        /* 8c042da8  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x8u);
        /* 8c042daa  mov #8,r0 */
        /* 8c042dac  fmov.s @(r0,r13),fr2 */
        fr2 = rdf32(r13 + 0x8u);
        /* 8c042dae  mov #4,r0 */
        /* 8c042db0  fmov.s @(r0,r15),fr1 */
        fr1 = rdf32(r15 + 0x4u);
        /* 8c042db2  mova @(0x8c042e70),r0 */
        /* 8c042db4  fsub fr3,fr2 */
        fr2 = fr2 - fr3;
        /* 8c042db6  fneg fr0 */
        fr0 = -fr0;
        /* 8c042db8  fsub fr3,fr1 */
        fr1 = fr1 - fr3;
        /* 8c042dba  fmov.s @r15,fr3 */
        fr3 = rdf32(r15);
        /* 8c042dbc  mov r13,r5 */
        /* 8c042dbe  mov r13,r6 */
        /* 8c042dc0  add #60,r5 */
        r5 = r13 + 60u;
        /* 8c042dc2  fmov fr2,fr4 */
        fr4 = fr2;
        /* 8c042dc4  add #72,r6 */
        r6 = r13 + 72u;
        /* 8c042dc6  fdiv fr1,fr4 */
        /* 8c042dc8  fadd fr0,fr4 */
        /* 8c042dca  fmov.s @r0,fr0 */
        /* 8c042dcc  fmac fr0,fr4,fr3 */
        fr3 = sh4_fmac(rdf32(0x8c042e70u), ((fr4 / fr1) + fr0), fr3);
        /* 8c042dce  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
        /* 8c042dd0  fmov fr3,fr4 */
        fr4 = fr3;
        /* 8c042dd2  bsr 0x8c042362; 8c042dd4  mov r11,r4 */
        r4 = r11;
        a.r[0] = r11;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042362u, &a);
        r11 = sh4_r(11); r13 = sh4_r(13);
        /* 8c042dd6  mov r13,r5 */
        /* 8c042dd8  fmov.s @r15,fr4 */
        fr4 = rdf32(r15);
        /* 8c042dda  add #48,r5 */
        r5 = r13 + 48u;
        /* 8c042ddc  mov r11,r6 */
        /* 8c042dde  bsr 0x8c042362; 8c042de0  mov r11,r4 */
        r4 = r11;
        a.r[0] = r11;
        a.r[1] = r5;
        a.r[2] = r11;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042362u, &a);
        r11 = sh4_r(11); r13 = sh4_r(13);
        /* 8c042de2  mov r13,r5 */
        /* 8c042de4  fmov.s @r15,fr4 */
        fr4 = rdf32(r15);
        /* 8c042de6  add #36,r5 */
        r5 = r13 + 36u;
        /* 8c042de8  mov r11,r6 */
        /* 8c042dea  bsr 0x8c042362; 8c042dec  mov r11,r4 */
        r4 = r11;
        a.r[0] = r11;
        a.r[1] = r5;
        a.r[2] = r11;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042362u, &a);
        /* 8c042dee  fldi0 fr4 */
        fr4 = 0.0f;
        /* 8c042df0  mov r15,r4 */
        r4 = r15;
        /* 8c042df2  fldi0 fr6 */
        fr6 = 0.0f;
        /* 8c042df4  fldi1 fr5 */
        fr5 = 1.0f;
        /* 8c042df6  bsr 0x8c0422dc; 8c042df8  add #12,r4 */
        r4 += 12u;
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        r0 = tc_call(0x8c0422dcu, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c042dfa  mova @(0x8c042e78),r0 */
        /* 8c042dfc  fmov.s @r15,fr4 */
        fr4 = rdf32(r15);
        /* 8c042dfe  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c042e78u);
        /* 8c042e00  mov r13,r5 */
        /* 8c042e02  mov r13,r6 */
        /* 8c042e04  mov r12,r4 */
        r4 = r12;
        /* 8c042e06  fmul fr3,fr4 */
        fr4 = fr4 * fr3;
        /* 8c042e08  add #60,r5 */
        r5 = r13 + 60u;
        /* 8c042e0a  add #72,r6 */
        r6 = r13 + 72u;
        /* 8c042e0c  bsr 0x8c042362; 8c042e0e  add #24,r4 */
        r4 += 24u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042362u, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c042e10  fldi1 fr3 */
        fr3 = 1.0f;
        /* 8c042e12  fadd fr3,fr3 */
        fr3 = fr3 + fr3;
        /* 8c042e14  fmov.s @r15,fr4 */
        fr4 = rdf32(r15);
        /* 8c042e16  mov r13,r5 */
        /* 8c042e18  mov r12,r6 */
        /* 8c042e1a  mov r12,r4 */
        r4 = r12;
        /* 8c042e1c  add #48,r5 */
        r5 = r13 + 48u;
        /* 8c042e1e  fmul fr3,fr4 */
        fr4 = fr4 * fr3;
        /* 8c042e20  add #24,r6 */
        r6 = r12 + 24u;
        /* 8c042e22  bsr 0x8c042362; 8c042e24  add #24,r4 */
        r4 += 24u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = 0;
        a.fr[2] = 0;
        r0 = tc_call(0x8c042362u, &a);
        r10 = sh4_r(10); r12 = sh4_r(12);
        /* 8c042e26  mov r12,r5 */
        /* 8c042e28  mov r15,r6 */
        /* 8c042e2a  add #24,r5 */
        r5 = r12 + 24u;
        /* 8c042e2c  add #12,r6 */
        r6 = r15 + 12u;
        /* 8c042e2e  jsr @r10; 8c042e30  mov r12,r4 */
        r4 = r12;
        a.r[0] = r12;
        a.r[1] = r5;
        a.r[2] = r6;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        r0 = tc_call(r10, &a);
        /* 8c042e32  bra 0x8c042e60; 8c042e34  nop */
    } while (0);
    /* 8c042e60  mov #1,r0 */
    r0 = 0x1u;
    /* 8c042e62  add #48,r15 */
    r15 += 48u;
    /* 8c042e64  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c042e66  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c042e68  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c042e6a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c042e6c  rts; 8c042e6e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
