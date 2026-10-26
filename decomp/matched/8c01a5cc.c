#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c01a5cc(s32 param_r4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c01a5cc  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c01a5ce  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c01a5d0  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c01a5d2  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c01a5d4  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c01a5d6  mov.w @(0x8c01a680),r0 */
    /* 8c01a5d8  add r0,r15 */
    r15 += 0xffffff50u;
    /* 8c01a5da  mov.w @(0x8c01a682),r0 */
    /* 8c01a5dc  mov.l @(r0,r4),r11 */
    r11 = rd32(r4 + 0x108u);
    /* 8c01a5de  add #4,r0 */
    /* 8c01a5e0  mov.l @(r0,r4),r4 */
    r4 = rd32(r4 + 0x10cu);
    /* 8c01a5e2  mov.w @(0x8c01a684),r0 */
    /* 8c01a5e4  mov.l @(r0,r4),r0 */
    /* 8c01a5e6  tst #0x01,r0 */
    t = (rd32(r4 + 0x214u) & 0x01u) == 0;
    /* 8c01a5e8  bt/s 0x8c01a5ee; 8c01a5ea  mov #0,r13 */
    r13 = 0x0u;
    if (!t) {
        /* 8c01a5ec  add #1,r13 */
        r13 += 1u;
    }
    /* 8c01a5ee  mov.w @(0x8c01a684),r0 */
    /* 8c01a5f0  mov.l @(r0,r4),r0 */
    /* 8c01a5f2  tst #0x02,r0 */
    /* 8c01a5f4  bt 0x8c01a5f8 */
    if ((rd32(r4 + 0x214u) & 0x02u) != 0) {
        /* 8c01a5f6  add #1,r13 */
        r13 += 1u;
    }
    /* 8c01a5f8  mov.w @(0x8c01a684),r0 */
    /* 8c01a5fa  mov.l @(r0,r4),r0 */
    /* 8c01a5fc  tst #0x04,r0 */
    /* 8c01a5fe  bt 0x8c01a602 */
    if ((rd32(r4 + 0x214u) & 0x04u) != 0) {
        /* 8c01a600  add #1,r13 */
        r13 += 1u;
    }
    /* 8c01a602  mov.w @(0x8c01a684),r0 */
    /* 8c01a604  mov.l @(r0,r4),r0 */
    /* 8c01a606  tst #0x08,r0 */
    t = (rd32(r4 + 0x214u) & 0x08u) == 0;
    /* 8c01a608  bt/s 0x8c01a60e; 8c01a60a  mov r11,r12 */
    r12 = r11;
    if (!t) {
        /* 8c01a60c  add #1,r13 */
        r13 += 1u;
    }
    /* 8c01a60e  mova @(0x8c01a694),r0 */
    /* 8c01a610  mov.l @(0x8c01a698),r3 */
    /* 8c01a612  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c01a694u);
    /* 8c01a614  add #84,r12 */
    r12 += 84u;
    /* 8c01a616  mov.w @(0x8c01a686),r0 */
    /* 8c01a618  mov r11,r10 */
    r10 = r11;
    /* 8c01a61a  mov.w @(0x8c01a688),r4 */
    r4 = 0x8cu;
    /* 8c01a61c  mov r10,r5 */
    /* 8c01a61e  fmov.s @(r0,r12),fr2 */
    fr2 = rdf32(r12 + 0x84u);
    /* 8c01a620  mov #4,r0 */
    r0 = 0x4u;
    /* 8c01a622  fmul fr3,fr2 */
    fr2 = fr2 * fr3;
    /* 8c01a624  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c01a626  jsr @r3; 8c01a628  add r15,r4 */
    r4 += r15;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    a.r[0] = r4;
    a.r[1] = r10;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    r0 = tc_call(0x8c062e1eu, &a);
    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
    /* 8c01a62a  mov.w @(0x8c01a68c),r4 */
    /* 8c01a62c  mov r15,r6 */
    /* 8c01a62e  mov.w @(0x8c01a68a),r0 */
    /* 8c01a630  add #116,r6 */
    r6 = r15 + 116u;
    /* 8c01a632  add r15,r4 */
    r4 = 0xa4u + r15;
    /* 8c01a634  mov r6,r5 */
    /* 8c01a636  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c01a638  add #8,r5 */
    r5 = r6 + 8u;
    /* 8c01a63a  fmov.s @(r0,r11),fr7 */
    fr7 = rdf32(r11 + 0x138u);
    /* 8c01a63c  mov #3,r7 */
    r7 = 0x3u;
    /* 8c01a63e  fmov.s @r4+,fr5 */
    fr5 = rdf32(r4);
    r4 += 4u;
    /* 8c01a640  cmp/ge r7,r13 */
    t = (s32)r13 >= (s32)0x3u;
    /* 8c01a642  fmul fr7,fr6 */
    fr6 = fr6 * fr7;
    /* 8c01a644  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c01a646  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c01a648  fmul fr7,fr4 */
    fr4 = fr4 * fr7;
    /* 8c01a64a  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c01a64c  fmov.s fr5,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr5);
    /* 8c01a64e  bf/s 0x8c01a65c; 8c01a650  fmov.s fr6,@r6 */
    wrf32(r6, fr6);
    /* 8c01a652  mov.w @(0x8c01a68e),r0 */
    /* 8c01a654  fldi0 fr3 */
    /* 8c01a656  fmov.s @(r0,r11),fr2 */
    /* 8c01a658  fcmp/gt fr2,fr3 */
    /* 8c01a65a  bf 0x8c01a69c */
    if (!t || (0.0f) > rdf32(r11 + 0x13cu)) {
        /* 8c01a65c  mov.w @(0x8c01a690),r4 */
        /* 8c01a65e  mov r15,r6 */
        /* 8c01a660  mov.w @(0x8c01a68e),r0 */
        /* 8c01a662  add #104,r6 */
        r6 = r15 + 104u;
        /* 8c01a664  add r15,r4 */
        r4 = 0x98u + r15;
        /* 8c01a666  mov r6,r5 */
        /* 8c01a668  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c01a66a  add #8,r5 */
        r5 = r6 + 8u;
        /* 8c01a66c  fmov.s @(r0,r11),fr7 */
        fr7 = rdf32(r11 + 0x13cu);
        /* 8c01a66e  fmov.s @r4+,fr5 */
        fr5 = rdf32(r4);
        r4 += 4u;
        /* 8c01a670  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c01a672  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c01a674  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c01a676  fmul fr7,fr4 */
        fr4 = fr4 * fr7;
        /* 8c01a678  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c01a67a  fmov.s fr5,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr5);
        /* 8c01a67c  bra 0x8c01a6c4; 8c01a67e  fmov.s fr6,@r6 */
        wrf32(r6, fr6);
    } else {
        /* 8c01a69c  mova @(0x8c01a7fc),r0 */
        /* 8c01a69e  mov.w @(0x8c01a7f2),r4 */
        /* 8c01a6a0  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c01a7fcu);
        /* 8c01a6a2  mov r15,r6 */
        /* 8c01a6a4  mov.w @(0x8c01a7f0),r0 */
        /* 8c01a6a6  add r15,r4 */
        r4 = 0x98u + r15;
        /* 8c01a6a8  fmov.s @r4+,fr5 */
        fr5 = rdf32(r4);
        r4 += 4u;
        /* 8c01a6aa  add #104,r6 */
        r6 = r15 + 104u;
        /* 8c01a6ac  fmov.s @(r0,r11),fr7 */
        fr7 = rdf32(r11 + 0x13cu);
        /* 8c01a6ae  mov r6,r5 */
        /* 8c01a6b0  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c01a6b2  add #8,r5 */
        r5 = r6 + 8u;
        /* 8c01a6b4  fmul fr3,fr7 */
        fr7 = fr7 * fr3;
        /* 8c01a6b6  fmov.s @r4,fr4 */
        /* 8c01a6b8  fmul fr7,fr4 */
        fr4 = rdf32(r4) * fr7;
        /* 8c01a6ba  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c01a6bc  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c01a6be  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c01a6c0  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c01a6c2  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
    }
    /* 8c01a6c4  cmp/ge r7,r13 */
    /* 8c01a6c6  bf 0x8c01a704 */
    if ((s32)r13 >= (s32)r7) {
        /* 8c01a6c8  mov.w @(0x8c01a7f2),r5 */
        /* 8c01a6ca  mov r12,r4 */
        r4 = r12;
        /* 8c01a6cc  mov.l @(0x8c01a800),r3 */
        /* 8c01a6ce  add r15,r5 */
        r5 = 0x98u + r15;
        /* 8c01a6d0  jsr @r3; 8c01a6d2  add #84,r4 */
        r4 += 84u;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = 0;
        r0 = tc_call(0x8c0612ccu, &a);
        fr0 = u2f(r0);
        r11 = sh4_r(11); r12 = sh4_r(12);
        /* 8c01a6d4  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c01a6d6  fmov fr0,fr4 */
        fr4 = fr0;
        /* 8c01a6d8  fcmp/gt fr4,fr3 */
        /* 8c01a6da  bf 0x8c01a704 */
        if (fr3 > fr4) {
            /* 8c01a6dc  mov.w @(0x8c01a7f2),r4 */
            /* 8c01a6de  mov r12,r6 */
            /* 8c01a6e0  add #84,r6 */
            r6 = r12 + 84u;
            /* 8c01a6e2  fmov fr4,fr10 */
            fr10 = fr4;
            /* 8c01a6e4  mov r6,r5 */
            /* 8c01a6e6  add r15,r4 */
            r4 = 0x98u + r15;
            /* 8c01a6e8  fmov.s @r5+,fr5 */
            fr5 = rdf32(r6);
            r5 = r6 + 4u;
            /* 8c01a6ea  fmov.s @r4+,fr9 */
            fr9 = rdf32(r4);
            r4 += 4u;
            /* 8c01a6ec  fmov.s @r5+,fr6 */
            fr6 = rdf32(r5);
            r5 += 4u;
            /* 8c01a6ee  fmov.s @r4+,fr8 */
            fr8 = rdf32(r4);
            r4 += 4u;
            /* 8c01a6f0  fneg fr10 */
            fr10 = -fr10;
            /* 8c01a6f2  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c01a6f4  fmov.s @r5,fr7 */
            fr7 = rdf32(r5);
            /* 8c01a6f6  fmov fr10,fr0 */
            fr0 = fr10;
            /* 8c01a6f8  fmac fr0,fr8,fr6 */
            fr6 = sh4_fmac(fr0, fr8, fr6);
            /* 8c01a6fa  fmac fr0,fr4,fr7 */
            fr7 = sh4_fmac(fr0, fr4, fr7);
            /* 8c01a6fc  fmac fr0,fr9,fr5 */
            fr5 = sh4_fmac(fr0, fr9, fr5);
            /* 8c01a6fe  fmov.s fr7,@r5 */
            wrf32(r5, fr7);
            /* 8c01a700  fmov.s fr6,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr6);
            /* 8c01a702  fmov.s fr5,@r6 */
            wrf32(r6, fr5);
        }
    }
    /* 8c01a704  mov r12,r4 */
    /* 8c01a706  add #84,r4 */
    r4 = r12 + 84u;
    /* 8c01a708  mov.w @(0x8c01a7f4),r0 */
    /* 8c01a70a  mov r15,r6 */
    /* 8c01a70c  fmov.s @r4+,fr5 */
    fr5 = rdf32(r4);
    r4 += 4u;
    /* 8c01a70e  add #92,r6 */
    r6 = r15 + 92u;
    /* 8c01a710  fmov.s @(r0,r11),fr7 */
    fr7 = rdf32(r11 + 0x11cu);
    /* 8c01a712  mov r6,r5 */
    /* 8c01a714  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c01a716  add #8,r5 */
    r5 = r6 + 8u;
    /* 8c01a718  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c01a71a  mov r15,r7 */
    /* 8c01a71c  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c01a71e  fmul fr7,fr6 */
    fr6 = fr6 * fr7;
    /* 8c01a720  mov r15,r4 */
    /* 8c01a722  add #116,r4 */
    r4 = r15 + 116u;
    /* 8c01a724  fmul fr7,fr4 */
    fr4 = fr4 * fr7;
    /* 8c01a726  add #80,r7 */
    r7 = r15 + 80u;
    /* 8c01a728  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c01a72a  fmov.s fr6,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr6);
    /* 8c01a72c  mov r7,r5 */
    /* 8c01a72e  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c01a730  mov r15,r6 */
    /* 8c01a732  add #104,r6 */
    r6 = r15 + 104u;
    /* 8c01a734  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c01a736  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c01a738  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c01a73a  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c01a73c  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c01a73e  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c01a740  fmov.s @r4,fr5 */
    /* 8c01a742  fmov.s @r6,fr4 */
    /* 8c01a744  fsub fr4,fr5 */
    fr5 = rdf32(r4) - rdf32(r6);
    /* 8c01a746  mov r15,r6 */
    /* 8c01a748  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c01a74a  add #80,r6 */
    r6 = r15 + 80u;
    /* 8c01a74c  mov r15,r4 */
    /* 8c01a74e  add #92,r4 */
    r4 = r15 + 92u;
    /* 8c01a750  mov #4,r0 */
    /* 8c01a752  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c01a754  fmov.s fr8,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr8);
    /* 8c01a756  mov r6,r5 */
    /* 8c01a758  fmov.s fr9,@r7 */
    wrf32(r7, fr9);
    /* 8c01a75a  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c01a75c  fmov.s @r5+,fr5 */
    fr5 = rdf32(r6);
    r5 = r6 + 4u;
    /* 8c01a75e  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c01a760  fmov.s @r5+,fr7 */
    fr7 = rdf32(r5);
    r5 += 4u;
    /* 8c01a762  fsub fr8,fr5 */
    fr5 = fr5 - fr8;
    /* 8c01a764  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c01a766  mov r15,r4 */
    /* 8c01a768  fmov.s @r5,fr6 */
    fr6 = rdf32(r5);
    /* 8c01a76a  fsub fr9,fr7 */
    fr7 = fr7 - fr9;
    /* 8c01a76c  add #80,r4 */
    r4 = r15 + 80u;
    /* 8c01a76e  fsub fr4,fr6 */
    fr6 = fr6 - fr4;
    /* 8c01a770  fmov.s fr6,@r5 */
    wrf32(r5, fr6);
    /* 8c01a772  fmov.s fr7,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr7);
    /* 8c01a774  fldi1 fr7 */
    fr7 = 1.0f;
    /* 8c01a776  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c01a778  mov r12,r6 */
    /* 8c01a77a  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c01a77c  add #72,r6 */
    r6 = r12 + 72u;
    /* 8c01a77e  mov r6,r5 */
    /* 8c01a780  add #8,r5 */
    r5 = r6 + 8u;
    /* 8c01a782  fdiv fr3,fr7 */
    fr7 = fr7 / fr3;
    /* 8c01a784  fmov.s @r4+,fr5 */
    fr5 = rdf32(r4);
    r4 += 4u;
    /* 8c01a786  mova @(0x8c01a804),r0 */
    /* 8c01a788  fldi0 fr3 */
    fr3 = 0.0f;
    /* 8c01a78a  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c01a78c  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c01a78e  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c01a790  fmul fr7,fr6 */
    fr6 = fr6 * fr7;
    /* 8c01a792  mov r12,r4 */
    /* 8c01a794  add #120,r4 */
    r4 = r12 + 120u;
    /* 8c01a796  fmul fr7,fr4 */
    fr4 = fr4 * fr7;
    /* 8c01a798  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c01a79a  fmov.s fr6,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr6);
    /* 8c01a79c  fmov.s fr5,@r6 */
    wrf32(r6, fr5);
    /* 8c01a79e  mov r15,r6 */
    /* 8c01a7a0  fmov.s @r4+,fr6 */
    fr6 = rdf32(r4);
    r4 += 4u;
    /* 8c01a7a2  add #116,r6 */
    r6 = r15 + 116u;
    /* 8c01a7a4  fmov.s @r0,fr7 */
    fr7 = rdf32(0x8c01a804u);
    /* 8c01a7a6  mov r6,r5 */
    /* 8c01a7a8  fmov.s @r4+,fr5 */
    fr5 = rdf32(r4);
    r4 += 4u;
    /* 8c01a7aa  add #8,r5 */
    r5 = r6 + 8u;
    /* 8c01a7ac  mov.w @(0x8c01a7f6),r0 */
    /* 8c01a7ae  fmul fr7,fr6 */
    fr6 = fr6 * fr7;
    /* 8c01a7b0  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c01a7b2  fmul fr7,fr5 */
    fr5 = fr5 * fr7;
    /* 8c01a7b4  fmul fr7,fr4 */
    fr4 = fr4 * fr7;
    /* 8c01a7b6  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c01a7b8  fmov.s fr5,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr5);
    /* 8c01a7ba  fmov.s fr6,@r6 */
    wrf32(r6, fr6);
    /* 8c01a7bc  fmov.s @(r0,r11),fr2 */
    /* 8c01a7be  fcmp/eq fr3,fr2 */
    /* 8c01a7c0  bt 0x8c01a80c */
    if (rdf32(r11 + 0x138u) != fr3) {
        /* 8c01a7c2  mova @(0x8c01a808),r0 */
        /* 8c01a7c4  mov.w @(0x8c01a7f2),r4 */
        /* 8c01a7c6  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c01a808u);
        /* 8c01a7c8  mov r15,r6 */
        /* 8c01a7ca  mov.w @(0x8c01a7f8),r0 */
        /* 8c01a7cc  add r15,r4 */
        r4 = 0x98u + r15;
        /* 8c01a7ce  fmov.s @r4+,fr5 */
        fr5 = rdf32(r4);
        r4 += 4u;
        /* 8c01a7d0  add #104,r6 */
        r6 = r15 + 104u;
        /* 8c01a7d2  fmov.s @(r0,r11),fr1 */
        fr1 = rdf32(r11 + 0x134u);
        /* 8c01a7d4  mov r6,r5 */
        /* 8c01a7d6  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c01a7d8  add #8,r5 */
        r5 = r6 + 8u;
        /* 8c01a7da  fmul fr2,fr1 */
        fr1 = fr1 * fr2;
        /* 8c01a7dc  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c01a7de  fmov fr1,fr7 */
        /* 8c01a7e0  fneg fr7 */
        fr7 = -fr1;
        /* 8c01a7e2  fmul fr7,fr4 */
        fr4 = fr4 * fr7;
        /* 8c01a7e4  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c01a7e6  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c01a7e8  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c01a7ea  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c01a7ec  bra 0x8c01a838; 8c01a7ee  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
    } else {
        /* 8c01a80c  mova @(0x8c01a95c),r0 */
        /* 8c01a80e  mov.w @(0x8c01a954),r4 */
        /* 8c01a810  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c01a95cu);
        /* 8c01a812  mov r15,r6 */
        /* 8c01a814  mov.w @(0x8c01a952),r0 */
        /* 8c01a816  add r15,r4 */
        r4 = 0x98u + r15;
        /* 8c01a818  fmov.s @r4+,fr5 */
        fr5 = rdf32(r4);
        r4 += 4u;
        /* 8c01a81a  add #104,r6 */
        r6 = r15 + 104u;
        /* 8c01a81c  fmov.s @(r0,r11),fr1 */
        fr1 = rdf32(r11 + 0x134u);
        /* 8c01a81e  mov r6,r5 */
        /* 8c01a820  fmov.s @r4+,fr6 */
        fr6 = rdf32(r4);
        r4 += 4u;
        /* 8c01a822  add #8,r5 */
        r5 = r6 + 8u;
        /* 8c01a824  fmul fr2,fr1 */
        fr1 = fr1 * fr2;
        /* 8c01a826  fmov.s @r4,fr4 */
        fr4 = rdf32(r4);
        /* 8c01a828  fmov fr1,fr7 */
        /* 8c01a82a  fneg fr7 */
        fr7 = -fr1;
        /* 8c01a82c  fmul fr7,fr4 */
        fr4 = fr4 * fr7;
        /* 8c01a82e  fmul fr7,fr5 */
        fr5 = fr5 * fr7;
        /* 8c01a830  fmul fr7,fr6 */
        fr6 = fr6 * fr7;
        /* 8c01a832  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c01a834  fmov.s fr6,@-r5 */
        r5 -= 4u;
        wrf32(r5, fr6);
        /* 8c01a836  fmov.s fr5,@r6 */
        wrf32(r6, fr5);
    }
    /* 8c01a838  mov r15,r4 */
    /* 8c01a83a  mov r15,r6 */
    /* 8c01a83c  add #104,r4 */
    r4 = r15 + 104u;
    /* 8c01a83e  mov r12,r7 */
    /* 8c01a840  add #116,r6 */
    r6 = r15 + 116u;
    /* 8c01a842  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c01a844  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c01a846  add #96,r7 */
    r7 = r12 + 96u;
    /* 8c01a848  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c01a84a  mov r7,r5 */
    /* 8c01a84c  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c01a84e  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c01a850  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c01a852  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c01a854  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c01a856  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c01a858  fldi0 fr6 */
    fr6 = 0.0f;
    /* 8c01a85a  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c01a85c  fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c01a85e  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c01a860  fmov.s fr8,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr8);
    /* 8c01a862  mov r15,r5 */
    /* 8c01a864  add #116,r5 */
    r5 = r15 + 116u;
    /* 8c01a866  fldi0 fr5 */
    fr5 = 0.0f;
    /* 8c01a868  mov r5,r4 */
    /* 8c01a86a  add #8,r4 */
    r4 = r5 + 8u;
    /* 8c01a86c  fmov.s fr9,@r7 */
    wrf32(r7, fr9);
    /* 8c01a86e  fmov.s fr6,@r4 */
    wrf32(r4, fr6);
    /* 8c01a870  fmov.s fr4,@-r4 */
    r4 -= 4u;
    wrf32(r4, fr4);
    /* 8c01a872  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c01a874  mov r15,r5 */
    /* 8c01a876  add #116,r5 */
    r5 = r15 + 116u;
    /* 8c01a878  mov.w @(0x8c01a954),r4 */
    /* 8c01a87a  fmov.s @r5+,fr6 */
    fr6 = rdf32(r5);
    r5 += 4u;
    /* 8c01a87c  add r15,r4 */
    r4 = 0x98u + r15;
    /* 8c01a87e  mov.w @(0x8c01a956),r7 */
    /* 8c01a880  fmov.s @r4+,fr10 */
    fr10 = rdf32(r4);
    r4 += 4u;
    /* 8c01a882  fmov.s @r5+,fr7 */
    fr7 = rdf32(r5);
    r5 += 4u;
    /* 8c01a884  add r15,r7 */
    r7 = 0x80u + r15;
    /* 8c01a886  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c01a888  mov r7,r6 */
    /* 8c01a88a  fmov.s @r5,fr4 */
    fr4 = rdf32(r5);
    /* 8c01a88c  add #8,r6 */
    r6 = r7 + 8u;
    /* 8c01a88e  fmov fr9,fr3 */
    fr3 = fr9;
    /* 8c01a890  fmul fr6,fr9 */
    fr9 = fr9 * fr6;
    /* 8c01a892  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c01a894  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c01a896  mov.w @(0x8c01a956),r4 */
    r4 = 0x80u;
    /* 8c01a898  fmov fr5,fr2 */
    fr2 = fr5;
    /* 8c01a89a  fmul fr6,fr5 */
    fr5 = fr5 * fr6;
    /* 8c01a89c  fmul fr7,fr2 */
    fr2 = fr2 * fr7;
    /* 8c01a89e  mov.l @(0x8c01a960),r2 */
    /* 8c01a8a0  fmov fr3,fr8 */
    fr8 = fr3;
    /* 8c01a8a2  fmov fr10,fr3 */
    fr3 = fr10;
    /* 8c01a8a4  fmul fr7,fr10 */
    fr10 = fr10 * fr7;
    /* 8c01a8a6  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c01a8a8  fsub fr2,fr8 */
    fr8 = fr8 - fr2;
    /* 8c01a8aa  fmov fr10,fr4 */
    /* 8c01a8ac  fsub fr9,fr4 */
    fr4 = fr10 - fr9;
    /* 8c01a8ae  fsub fr3,fr5 */
    fr5 = fr5 - fr3;
    /* 8c01a8b0  fmov.s fr4,@r6 */
    wrf32(r6, fr4);
    /* 8c01a8b2  fmov.s fr5,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr5);
    /* 8c01a8b4  fmov.s fr8,@r7 */
    wrf32(r7, fr8);
    /* 8c01a8b6  jsr @r2; 8c01a8b8  add r15,r4 */
    r4 += r15;
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = 0;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    r11 = sh4_r(11);
    /* 8c01a8ba  mova @(0x8c01a964),r0 */
    /* 8c01a8bc  fmov.s @r0,fr3 */
    /* 8c01a8be  fcmp/gt fr3,fr0 */
    /* 8c01a8c0  bf 0x8c01a9ac */
    if (fr0 > rdf32(0x8c01a964u)) {
        /* 8c01a8c2  mov.w @(0x8c01a958),r0 */
        /* 8c01a8c4  fldi1 fr5 */
        fr5 = 1.0f;
        /* 8c01a8c6  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0x9cu);
        /* 8c01a8c8  fneg fr5 */
        fr5 = -fr5;
        /* 8c01a8ca  fcmp/gt fr4,fr5 */
        /* 8c01a8cc  bf 0x8c01a8d2 */
        if (fr5 > fr4) {
            /* 8c01a8ce  bra 0x8c01a8da; 8c01a8d0  fmov fr5,fr4 */
            fr4 = fr5;
        } else {
            /* 8c01a8d2  fldi1 fr2 */
            fr2 = 1.0f;
            /* 8c01a8d4  fcmp/gt fr2,fr4 */
            /* 8c01a8d6  bf 0x8c01a8da */
            if (fr4 > fr2) {
                /* 8c01a8d8  fmov fr2,fr4 */
                fr4 = fr2;
            }
        }
        /* 8c01a8da  mov.l @(0x8c01a968),r2 */
        /* 8c01a8dc  jsr @r2; 8c01a8de  nop */
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c067f90u, &a);
        fr0 = u2f(r0);
        /* 8c01a8e0  mov.w @(0x8c01a956),r5 */
        /* 8c01a8e2  mov.w @(0x8c01a956),r4 */
        r4 = 0x80u;
        /* 8c01a8e4  mov.l @(0x8c01a96c),r3 */
        /* 8c01a8e6  add r15,r5 */
        r5 = 0x80u + r15;
        /* 8c01a8e8  fmov.s fr0,@r15 */
        wrf32(r15, fr0);
        /* 8c01a8ea  jsr @r3; 8c01a8ec  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = 0;
        r0 = tc_call(0x8c0612f4u, &a);
        r11 = sh4_r(11);
        /* 8c01a8ee  fmov.s @r15,fr2 */
        fr2 = rdf32(r15);
        /* 8c01a8f0  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c01a8f2  fcmp/gt fr3,fr2 */
        /* 8c01a8f4  bf 0x8c01a9ac */
        if (fr2 > fr3) {
            /* 8c01a8f6  mova @(0x8c01a970),r0 */
            /* 8c01a8f8  fmov.s @r0,fr1 */
            /* 8c01a8fa  fcmp/gt fr1,fr2 */
            /* 8c01a8fc  bf 0x8c01a980 */
            if (fr2 > rdf32(0x8c01a970u)) {
                /* 8c01a8fe  mova @(0x8c01a974),r0 */
                /* 8c01a900  fmov.s @r15,fr1 */
                fr1 = rdf32(r15);
                /* 8c01a902  fmov.s @r0,fr2 */
                fr2 = rdf32(0x8c01a974u);
                /* 8c01a904  mov r15,r4 */
                r4 = r15;
                /* 8c01a906  mov.w @(0x8c01a956),r5 */
                /* 8c01a908  fmul fr2,fr1 */
                fr1 = fr1 * fr2;
                /* 8c01a90a  mov.w @(0x8c01a95a),r3 */
                /* 8c01a90c  mov.l @(0x8c01a978),r2 */
                /* 8c01a90e  add r15,r5 */
                r5 = 0x80u + r15;
                /* 8c01a910  ftrc fr1,fpul */
                fpul = (u32)sh4_ftrc(fr1);
                /* 8c01a912  sts fpul,r6 */
                /* 8c01a914  add r3,r6 */
                r6 = fpul + 0xfffff000u;
                /* 8c01a916  jsr @r2; 8c01a918  add #44,r4 */
                r4 += 44u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                r0 = tc_call(0x8c0630aeu, &a);
                r10 = sh4_r(10);
                /* 8c01a91a  mov r15,r5 */
                /* 8c01a91c  mov.l @(0x8c01a97c),r3 */
                /* 8c01a91e  mov r15,r4 */
                r4 = r15;
                /* 8c01a920  mov r10,r6 */
                /* 8c01a922  add #44,r5 */
                r5 = r15 + 44u;
                /* 8c01a924  jsr @r3; 8c01a926  add #8,r4 */
                r4 += 8u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r10;
                a.r[3] = r7;
                a.fr[0] = 0;
                r0 = tc_call(0x8c06161cu, &a);
                r10 = sh4_r(10); r11 = sh4_r(11);
                /* 8c01a928  mov r15,r2 */
                /* 8c01a92a  add #8,r2 */
                r2 = r15 + 8u;
                /* 8c01a92c  mov.l @r2,r3 */
                r3 = rd32(r2);
                /* 8c01a92e  mov.l @(4,r2),r1 */
                r1 = rd32(r2 + 4u);
                /* 8c01a930  mov.l r3,@r10 */
                wr32(r10, r3);
                /* 8c01a932  mov.l r1,@(4,r10) */
                wr32(r10 + 4u, r1);
                /* 8c01a934  mov.l @(8,r2),r3 */
                r3 = rd32(r2 + 8u);
                /* 8c01a936  mov.l @(12,r2),r1 */
                r1 = rd32(r2 + 12u);
                /* 8c01a938  mov.l r3,@(8,r10) */
                wr32(r10 + 8u, r3);
                /* 8c01a93a  mov.l r1,@(12,r10) */
                wr32(r10 + 12u, r1);
                /* 8c01a93c  mov.l @(16,r2),r3 */
                r3 = rd32(r2 + 16u);
                /* 8c01a93e  mov.l @(20,r2),r1 */
                r1 = rd32(r2 + 20u);
                /* 8c01a940  mov.l r3,@(16,r10) */
                wr32(r10 + 16u, r3);
                /* 8c01a942  mov.l r1,@(20,r10) */
                wr32(r10 + 20u, r1);
                /* 8c01a944  mov.l @(24,r2),r3 */
                r3 = rd32(r2 + 24u);
                /* 8c01a946  mov.l @(28,r2),r1 */
                r1 = rd32(r2 + 28u);
                /* 8c01a948  mov.l r3,@(24,r10) */
                wr32(r10 + 24u, r3);
                /* 8c01a94a  mov.l r1,@(28,r10) */
                wr32(r10 + 28u, r1);
                /* 8c01a94c  mov.l @(32,r2),r3 */
                r3 = rd32(r2 + 32u);
                /* 8c01a94e  bra 0x8c01a9ac; 8c01a950  mov.l r3,@(32,r10) */
                wr32(r10 + 32u, r3);
            } else {
                /* 8c01a980  mov.w @(0x8c01aaa0),r5 */
                /* 8c01a982  mov r15,r4 */
                r4 = r15;
                /* 8c01a984  mov.w @(0x8c01aa9e),r0 */
                r0 = 0xa8u;
                /* 8c01a986  mov.l @(0x8c01aac0),r3 */
                /* 8c01a988  add r15,r5 */
                r5 = 0xa4u + r15;
                /* 8c01a98a  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
                /* 8c01a98c  jsr @r3; 8c01a98e  add #8,r4 */
                r4 += 8u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                r0 = tc_call(0x8c062310u, &a);
                /* 8c01a990  mov.l @(0x8c01aac4),r2 */
                /* 8c01a992  mov r15,r5 */
                /* 8c01a994  mov r15,r4 */
                r4 = r15;
                /* 8c01a996  add #8,r5 */
                r5 = r15 + 8u;
                /* 8c01a998  jsr @r2; 8c01a99a  add #8,r4 */
                r4 += 8u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = 0;
                r0 = tc_call(0x8c062e1eu, &a);
                r10 = sh4_r(10);
                /* 8c01a99c  mova @(0x8c01aac8),r0 */
                /* 8c01a99e  mov r15,r5 */
                /* 8c01a9a0  mov.l @(0x8c01aacc),r3 */
                /* 8c01a9a2  add #8,r5 */
                r5 = r15 + 8u;
                /* 8c01a9a4  fmov.s @r0,fr4 */
                fr4 = rdf32(0x8c01aac8u);
                /* 8c01a9a6  mov r10,r6 */
                /* 8c01a9a8  jsr @r3; 8c01a9aa  mov r10,r4 */
                r4 = r10;
                a.r[0] = r10;
                a.r[1] = r5;
                a.r[2] = r10;
                a.r[3] = r7;
                a.fr[0] = fr4;
                r0 = tc_call(0x8c063f34u, &a);
                r11 = sh4_r(11);
            }
        }
    }
    /* 8c01a9ac  mov.w @(0x8c01aaa2),r0 */
    /* 8c01a9ae  mov #0,r2 */
    /* 8c01a9b0  mov.w @(0x8c01aaa4),r1 */
    /* 8c01a9b2  mov.l r2,@(r0,r11) */
    wr32(r11 + 0x110u, 0x0u);
    /* 8c01a9b4  add r1,r15 */
    r15 += 0xb0u;
    /* 8c01a9b6  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c01a9b8  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c01a9ba  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c01a9bc  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c01a9be  rts; 8c01a9c0  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
