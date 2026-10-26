#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c077286(u32 param_1)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, arg_s0 = 0, arg_s1 = 0, arg_s2 = 0, arg_s3 = 0, arg_s4 = 0, arg_s5 = 0;
    f32 fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)arg_s0; (void)arg_s1; (void)arg_s2; (void)arg_s3; (void)arg_s4; (void)arg_s5; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c077286  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c077288  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c07728a  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c07728c  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c07728e  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c077290  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c077292  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c077294  mov.w @(0x8c077326),r0 */
    /* 8c077296  add r0,r15 */
    r15 += 0xffffff68u;
    /* 8c077298  mov.l @(0x8c077338),r2 */
    /* 8c07729a  mov.l r4,@r15 */
    wr32(r15, r4);
    /* 8c07729c  mov.l @r2,r3 */
    r3 = rd32(0x8c0fc468u);
    /* 8c07729e  jsr @r3; 8c0772a0  nop */
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.s[0] = rd32(r15);
    a.s[1] = rd32(r15 + 4u);
    a.s[2] = rd32(r15 + 8u);
    a.s[3] = rd32(r15 + 12u);
    a.s[4] = rd32(r15 + 16u);
    a.s[5] = rd32(r15 + 20u);
    r0 = tc_call(r3, &a);
    /* 8c0772a2  fldi1 fr2 */
    fr2 = 1.0f;
    /* 8c0772a4  fadd fr2,fr2 */
    fr2 = fr2 + fr2;
    /* 8c0772a6  mov.l @(0x8c07733c),r3 */
    /* 8c0772a8  mov.l r0,@(4,r15) */
    wr32(r15 + 4u, r0);
    /* 8c0772aa  mov #8,r0 */
    r0 = 0x8u;
    /* 8c0772ac  fmov.s @r3,fr3 */
    fr3 = rdf32(0x8c0fcdf8u);
    /* 8c0772ae  mov.l @(0x8c077340),r2 */
    /* 8c0772b0  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c0772b2  fmul fr2,fr3 */
    /* 8c0772b4  fmov.s @r2,fr1 */
    /* 8c0772b6  mova @(0x8c077344),r0 */
    /* 8c0772b8  fmov.s @r0,fr0 */
    /* 8c0772ba  mov #8,r0 */
    /* 8c0772bc  mov.l @(0x8c077350),r1 */
    /* 8c0772be  fdiv fr3,fr1 */
    /* 8c0772c0  mov.l @(0x8c07734c),r5 */
    /* 8c0772c2  fadd fr0,fr1 */
    fr1 = (rdf32(0x8c0fc430u) / (fr3 * fr2)) + rdf32(0x8c077344u);
    /* 8c0772c4  fmov.s @(r0,r15),fr0 */
    /* 8c0772c6  mova @(0x8c077348),r0 */
    /* 8c0772c8  fmov.s @r0,fr3 */
    /* 8c0772ca  mov #8,r0 */
    /* 8c0772cc  fmul fr0,fr1 */
    /* 8c0772ce  fmov fr2,fr0 */
    /* 8c0772d0  fmac fr0,fr1,fr3 */
    fr3 = sh4_fmac(fr2, (fr1 * rdf32(r15 + 0x8u)), rdf32(0x8c077348u));
    /* 8c0772d2  fmov.s @(r0,r15),fr1 */
    /* 8c0772d4  fdiv fr1,fr3 */
    /* 8c0772d6  ftrc fr3,fpul */
    fpul = (u32)sh4_ftrc((fr3 / rdf32(r15 + 0x8u)));
    /* 8c0772d8  sts fpul,r6 */
    r6 = fpul;
    /* 8c0772da  jsr @r1; 8c0772dc  mov.l @r15,r4 */
    r4 = rd32(r15);
    a.r[0] = r4;
    a.r[1] = 0x8c0a2794u;
    a.r[2] = r6;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    a.s[2] = 0;
    a.s[3] = 0;
    a.s[4] = 0;
    a.s[5] = 0;
    r0 = tc_call(0x8c06e6f0u, &a);
    /* 8c0772de  mov r0,r13 */
    r13 = r0;
    /* 8c0772e0  tst r13,r13 */
    /* 8c0772e2  bf 0x8c0772e8 */
    if (r0 != 0) {
        /* 8c0772e8  mov.l @(12,r13),r2 */
        r2 = rd32(r13 + 12u);
        /* 8c0772ea  lds r2,fpul */
        fpul = r2;
        /* 8c0772ec  cmp/pz r2 */
        t = (s32)r2 >= 0;
        /* 8c0772ee  bt/s 0x8c0772fa; 8c0772f0  float fpul,fr3 */
        fr3 = (f32)(s32)fpul;
        if (!t) {
            /* 8c0772f2  mov.l @(0x8c077354),r3 */
            /* 8c0772f4  lds r3,fpul */
            /* 8c0772f6  fsts fpul,fr2 */
            /* 8c0772f8  fadd fr2,fr3 */
            fr3 = fr3 + u2f(0x4f800000u);
        }
        /* 8c0772fa  mov.l @(0x8c07733c),r1 */
        /* 8c0772fc  mova @(0x8c077358),r0 */
        /* 8c0772fe  fldi1 fr1 */
        fr1 = 1.0f;
        /* 8c077300  fadd fr1,fr1 */
        fr1 = fr1 + fr1;
        /* 8c077302  fmov.s @r1,fr4 */
        fr4 = rdf32(0x8c0fcdf8u);
        /* 8c077304  mov #1,r10 */
        r10 = 0x1u;
        /* 8c077306  fmov.s @r0,fr2 */
        /* 8c077308  fmov fr4,fr0 */
        /* 8c07730a  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(fr4, fr3, rdf32(0x8c077358u));
        /* 8c07730c  fmov fr4,fr3 */
        /* 8c07730e  fmul fr1,fr3 */
        fr3 = fr4 * fr1;
        /* 8c077310  mov.l @(8,r13),r4 */
        r4 = rd32(r13 + 8u);
        /* 8c077312  mov.l @(0x8c07735c),r5 */
        r5 = 0x8c0a2790u;
        /* 8c077314  cmp/hi r10,r4 */
        t = r4 > 0x1u;
        /* 8c077316  fdiv fr3,fr2 */
        /* 8c077318  ftrc fr2,fpul */
        fpul = (u32)sh4_ftrc((fr2 / fr3));
        /* 8c07731a  sts fpul,r11 */
        r11 = fpul;
        /* 8c07731c  bf/s 0x8c077360; 8c07731e  add #2,r11 */
        r11 += 2u;
        if (!t) {
            /* 8c077360  mov #0,r6 */
            r6 = 0x0u;
        } else {
            /* 8c077320  bra 0x8c077362; 8c077322  mov r4,r6 */
            r6 = r4;
        }
        /* 8c077362  mov.l @(0x8c077490),r2 */
        /* 8c077364  mov r15,r4 */
        r4 = r15;
        /* 8c077366  mov.l @(0x8c07748c),r9 */
        r9 = 0xff7b7bdbu;
        /* 8c077368  mov #0,r7 */
        r7 = 0x0u;
        /* 8c07736a  mov.l r2,@-r15 */
        r15 -= 4u;
        wr32(r15, 0xffcfcf27u);
        /* 8c07736c  add #2,r6 */
        r6 += 2u;
        /* 8c07736e  mov.l r9,@-r15 */
        r15 -= 4u;
        wr32(r15, 0xff7b7bdbu);
        /* 8c077370  add #12,r4 */
        r4 += 12u;
        /* 8c077372  mov.l @(0x8c077494),r3 */
        /* 8c077374  mov.l r5,@-r15 */
        r15 -= 4u;
        wr32(r15, r5);
        /* 8c077376  jsr @r3; 8c077378  mov r11,r5 */
        r5 = r11;
        sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(13, r13);
        arg_s0 = rd32(r15);
        arg_s1 = rd32(r15 + 4u);
        arg_s2 = rd32(r15 + 8u);
        a.r[0] = r4;
        a.r[1] = r11;
        a.r[2] = r6;
        a.r[3] = 0x0u;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = arg_s0;
        a.s[1] = arg_s1;
        a.s[2] = arg_s2;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        r0 = tc_call(0x8c07a718u, &a);
        r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
        /* 8c07737a  mov.l @(8,r13),r3 */
        r3 = rd32(r13 + 8u);
        /* 8c07737c  mov.w @(0x8c077486),r8 */
        r8 = 0xffffff57u;
        /* 8c07737e  cmp/hi r10,r3 */
        t = r3 > r10;
        /* 8c077380  bf/s 0x8c0773c6; 8c077382  add #12,r15 */
        r15 += 12u;
        if (!t) {
            /* 8c0773c6  mov.l @(4,r13),r5 */
            /* 8c0773c8  mov r15,r4 */
            /* 8c0773ca  mov.l @(0x8c0774a0),r7 */
            /* 8c0773cc  mov #2,r6 */
            /* 8c0773ce  mov.l @r5,r5 */
            r5 = rd32(rd32(r13 + 4u));
            /* 8c0773d0  add #12,r4 */
            r4 = r15 + 12u;
            /* 8c0773d2  mov.l r8,@-r15 */
            r15 -= 4u;
            wr32(r15, r8);
            /* 8c0773d4  mov.l r9,@-r15 */
            r15 -= 4u;
            wr32(r15, r9);
            /* 8c0773d6  mov.l r5,@-r15 */
            r15 -= 4u;
            wr32(r15, r5);
            /* 8c0773d8  mov.l r7,@-r15 */
            r15 -= 4u;
            wr32(r15, 0x200000c0u);
            /* 8c0773da  mov #0,r7 */
            r7 = 0x0u;
            /* 8c0773dc  mov.l r6,@-r15 */
            r15 -= 4u;
            wr32(r15, 0x2u);
            /* 8c0773de  mov r7,r6 */
            r6 = 0x0u;
            /* 8c0773e0  mov.l @(0x8c07749c),r3 */
            /* 8c0773e2  mov.l r11,@-r15 */
            r15 -= 4u;
            wr32(r15, r11);
            /* 8c0773e4  jsr @r3; 8c0773e6  mov #1,r5 */
            r5 = 0x1u;
            sh4_set_r(8, r8);
            arg_s0 = rd32(r15);
            arg_s1 = rd32(r15 + 4u);
            arg_s2 = rd32(r15 + 8u);
            arg_s3 = rd32(r15 + 12u);
            arg_s4 = rd32(r15 + 16u);
            arg_s5 = rd32(r15 + 20u);
            a.r[0] = r4;
            a.r[1] = 0x1u;
            a.r[2] = 0x0u;
            a.r[3] = 0x0u;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.s[0] = arg_s0;
            a.s[1] = arg_s1;
            a.s[2] = arg_s2;
            a.s[3] = arg_s3;
            a.s[4] = arg_s4;
            a.s[5] = arg_s5;
            r0 = tc_call(0x8c07a4c8u, &a);
            r8 = sh4_r(8); r12 = sh4_r(12);
            /* 8c0773e8  add #24,r15 */
            r15 += 24u;
        } else {
            /* 8c077384  mov.l @(8,r13),r3 */
            r3 = rd32(r13 + 8u);
            /* 8c077386  mov #0,r12 */
            r12 = 0x0u;
            /* 8c077388  mov r12,r2 */
            /* 8c07738a  cmp/hs r3,r2 */
            /* 8c07738c  bt 0x8c0773ea */
            if (0x0u < r3) {
                do {
                    /* 8c07738e  mov.l @(4,r13),r0 */
                    r0 = rd32(r13 + 4u);
                    /* 8c077390  mov r12,r5 */
                    /* 8c077392  mov r15,r4 */
                    r4 = r15;
                    /* 8c077394  shll2 r5 */
                    /* 8c077396  mov.l @(r0,r5),r5 */
                    r5 = rd32(r0 + (r12 << 2));
                    /* 8c077398  mov r12,r7 */
                    /* 8c07739a  mov.l r10,@r15 */
                    wr32(r15, r10);
                    /* 8c07739c  add #1,r7 */
                    r7 = r12 + 1u;
                    /* 8c07739e  mov.l r8,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r8);
                    /* 8c0773a0  add #12,r4 */
                    r4 += 12u;
                    /* 8c0773a2  mov.l r9,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r9);
                    /* 8c0773a4  mov.l @(0x8c077498),r6 */
                    /* 8c0773a6  mov.l r5,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r5);
                    /* 8c0773a8  mov.l r6,@-r15 */
                    r15 -= 4u;
                    wr32(r15, 0x20000040u);
                    /* 8c0773aa  mov #0,r6 */
                    r6 = 0x0u;
                    /* 8c0773ac  mov.l @(16,r15),r3 */
                    r3 = rd32(r15 + 16u);
                    /* 8c0773ae  mov.l r3,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r3);
                    /* 8c0773b0  mov.l @(0x8c07749c),r3 */
                    /* 8c0773b2  mov.l r11,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r11);
                    /* 8c0773b4  jsr @r3; 8c0773b6  mov r6,r5 */
                    r5 = r6;
                    sh4_set_r(8, r8); sh4_set_r(12, r12);
                    arg_s0 = rd32(r15);
                    arg_s1 = rd32(r15 + 4u);
                    arg_s2 = rd32(r15 + 8u);
                    arg_s3 = rd32(r15 + 12u);
                    arg_s4 = rd32(r15 + 16u);
                    arg_s5 = rd32(r15 + 20u);
                    a.r[0] = r4;
                    a.r[1] = 0x0u;
                    a.r[2] = 0x0u;
                    a.r[3] = r7;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.s[0] = arg_s0;
                    a.s[1] = arg_s1;
                    a.s[2] = arg_s2;
                    a.s[3] = arg_s3;
                    a.s[4] = arg_s4;
                    a.s[5] = arg_s5;
                    r0 = tc_call(0x8c07a4c8u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c0773b8  mov.l @(8,r13),r2 */
                    r2 = rd32(r13 + 8u);
                    /* 8c0773ba  add #1,r12 */
                    r12 += 1u;
                    /* 8c0773bc  cmp/hs r2,r12 */
                    t = r12 >= r2;
                    /* 8c0773be  bf/s 0x8c07738e; 8c0773c0  add #24,r15 */
                    r15 += 24u;
                } while (!t);
                /* 8c0773c2  bra 0x8c0773ea; 8c0773c4  nop */
            }
        }
        /* 8c0773ea  mova @(0x8c0774a4),r0 */
        /* 8c0773ec  mov.l @(0x8c0774a8),r3 */
        /* 8c0773ee  fmov.s @r0,fr5 */
        fr5 = rdf32(0x8c0774a4u);
        /* 8c0773f0  mov r15,r4 */
        r4 = r15;
        /* 8c0773f2  fmov fr5,fr4 */
        fr4 = fr5;
        /* 8c0773f4  jsr @r3; 8c0773f6  add #12,r4 */
        r4 += 12u;
        sh4_set_r(8, r8); sh4_set_r(12, r12);
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        r0 = tc_call(0x8c07c964u, &a);
        /* 8c0773f8  mov r15,r5 */
        /* 8c0773fa  mov.l @(0x8c0774ac),r4 */
        r4 = 0x8c077254u;
        /* 8c0773fc  mov #124,r0 */
        /* 8c0773fe  add #12,r5 */
        r5 = r15 + 12u;
        /* 8c077400  mov.l r4,@(r0,r5) */
        wr32(r5 + 0x7cu, 0x8c077254u);
        /* 8c077402  mov.l @(4,r15),r3 */
        /* 8c077404  tst r3,r3 */
        /* 8c077406  bt 0x8c077410 */
        if (rd32(r15 + 4u) != 0) {
            /* 8c077408  mov.l @(0x8c0774b0),r2 */
            /* 8c07740a  mov.l @r2,r3 */
            r3 = rd32(0x8c0fc464u);
            /* 8c07740c  jsr @r3; 8c07740e  nop */
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            a.s[1] = rd32(r15 + 4u);
            a.s[2] = rd32(r15 + 8u);
            a.s[3] = rd32(r15 + 12u);
            a.s[4] = rd32(r15 + 16u);
            a.s[5] = rd32(r15 + 20u);
            r0 = tc_call(r3, &a);
        }
        /* 8c077410  mov r15,r4 */
        r4 = r15;
        /* 8c077412  bsr 0x8c077c30; 8c077414  add #12,r4 */
        r4 += 12u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        r0 = tc_call(0x8c077c30u, &a);
        /* 8c077416  mov.l @(0x8c0774b4),r2 */
        /* 8c077418  mov r15,r4 */
        r4 = r15;
        /* 8c07741a  jsr @r2; 8c07741c  add #12,r4 */
        r4 += 12u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        r0 = tc_call(0x8c07abe0u, &a);
        r13 = sh4_r(13);
        /* 8c07741e  mov.l @(4,r15),r3 */
        /* 8c077420  tst r3,r3 */
        /* 8c077422  bt 0x8c07742c */
        if (rd32(r15 + 4u) != 0) {
            /* 8c077424  mov.l @(0x8c0774b8),r2 */
            /* 8c077426  mov.l @r2,r3 */
            r3 = rd32(0x8c0fc460u);
            /* 8c077428  jsr @r3; 8c07742a  nop */
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.s[0] = rd32(r15);
            a.s[1] = rd32(r15 + 4u);
            a.s[2] = rd32(r15 + 8u);
            a.s[3] = rd32(r15 + 12u);
            a.s[4] = rd32(r15 + 16u);
            a.s[5] = rd32(r15 + 20u);
            r0 = tc_call(r3, &a);
            r13 = sh4_r(13);
        }
        /* 8c07742c  mov.l @(0x8c0774bc),r3 */
        /* 8c07742e  jsr @r3; 8c077430  mov r13,r4 */
        r4 = r13;
        a.r[0] = r13;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.s[0] = 0;
        a.s[1] = 0;
        a.s[2] = 0;
        a.s[3] = 0;
        a.s[4] = 0;
        a.s[5] = 0;
        r0 = tc_call(0x8c06e926u, &a);
        r13 = sh4_r(13);
    } else {
        /* 8c0772e4  bra 0x8c077432; 8c0772e6  nop */
    }
    /* 8c077432  mov.w @(0x8c077488),r1 */
    /* 8c077434  add r1,r15 */
    r15 += 0x98u;
    /* 8c077436  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c077438  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c07743a  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c07743c  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c07743e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c077440  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c077442  rts; 8c077444  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
