#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

void fn_8c06f78c(u32 param_2, u32 param_3)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_2;
    r5 = (u32)param_3;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c06f78c  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c06f78e  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c06f790  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c06f792  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c06f794  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c06f796  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c06f798  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c06f79a  mov.w @(0x8c06f7d6),r0 */
    /* 8c06f79c  add r0,r15 */
    r15 += 0xfffff9dcu;
    /* 8c06f79e  mov.l r4,@r15 */
    wr32(r15, r4);
    /* 8c06f7a0  mov.l r5,@(4,r15) */
    wr32(r15 + 4u, r5);
    /* 8c06f7a2  mov.l @r15,r0 */
    /* 8c06f7a4  mov.l @r0,r0 */
    r0 = rd32(rd32(r15));
    /* 8c06f7a6  tst #0x10,r0 */
    /* 8c06f7a8  bt 0x8c06f7e4 */
    if ((r0 & 0x10u) == 0) {
        /* 8c06f7e4  mov.l @(0x8c06f8c8),r3 */
        /* 8c06f7e6  mov.w @(0x8c06f8c2),r4 */
        r4 = 0x5f4u;
        /* 8c06f7e8  fldi1 fr4 */
        fr4 = 1.0f;
        /* 8c06f7ea  jsr @r3; 8c06f7ec  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c0622f6u, &a);
        /* 8c06f7ee  mov.w @(0x8c06f8c4),r5 */
        /* 8c06f7f0  mov #-7,r3 */
        /* 8c06f7f2  fldi0 fr4 */
        fr4 = 0.0f;
        /* 8c06f7f4  mov #76,r0 */
        /* 8c06f7f6  add r15,r5 */
        r5 = 0x618u + r15;
        /* 8c06f7f8  mov r5,r4 */
        /* 8c06f7fa  add #8,r4 */
        r4 = r5 + 8u;
        /* 8c06f7fc  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c06f7fe  fmov.s fr4,@r4 */
        wrf32(r4, fr4);
        /* 8c06f800  fmov.s fr4,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr4);
        /* 8c06f802  mov.l @r15,r4 */
        r4 = rd32(r15);
        /* 8c06f804  mov.l @r4,r2 */
        /* 8c06f806  and r3,r2 */
        /* 8c06f808  mov.l r2,@r4 */
        wr32(r4, (rd32(r4) & 0xfffffff9u));
        /* 8c06f80a  mov.l @(4,r15),r1 */
        r1 = rd32(r15 + 4u);
        /* 8c06f80c  mov.l @(r0,r4),r2 */
        r2 = rd32(r4 + 0x4cu);
        /* 8c06f80e  sub r2,r1 */
        r1 -= r2;
        /* 8c06f810  lds r1,fpul */
        fpul = r1;
        /* 8c06f812  cmp/pz r1 */
        t = (s32)r1 >= 0;
        /* 8c06f814  bt/s 0x8c06f820; 8c06f816  float fpul,fr3 */
        fr3 = (f32)(s32)fpul;
        if (!t) {
            /* 8c06f818  mov.l @(0x8c06f8cc),r2 */
            /* 8c06f81a  lds r2,fpul */
            /* 8c06f81c  fsts fpul,fr2 */
            /* 8c06f81e  fadd fr2,fr3 */
            fr3 = fr3 + u2f(0x4f800000u);
        }
        /* 8c06f820  mov #88,r0 */
        /* 8c06f822  mov.l @(r0,r4),r0 */
        r0 = rd32(r4 + 0x58u);
        /* 8c06f824  lds r0,fpul */
        fpul = r0;
        /* 8c06f826  cmp/pz r0 */
        t = (s32)r0 >= 0;
        /* 8c06f828  bt/s 0x8c06f834; 8c06f82a  float fpul,fr2 */
        fr2 = (f32)(s32)fpul;
        if (!t) {
            /* 8c06f82c  mov.l @(0x8c06f8cc),r2 */
            /* 8c06f82e  lds r2,fpul */
            /* 8c06f830  fsts fpul,fr1 */
            /* 8c06f832  fadd fr1,fr2 */
            fr2 = fr2 + u2f(0x4f800000u);
        }
        /* 8c06f834  fdiv fr2,fr3 */
        fr3 = fr3 / fr2;
        /* 8c06f836  fldi1 fr2 */
        fr2 = 1.0f;
        /* 8c06f838  mov #8,r0 */
        r0 = 0x8u;
        /* 8c06f83a  fcmp/gt fr2,fr3 */
        t = fr3 > fr2;
        /* 8c06f83c  bt/s 0x8c06f844; 8c06f83e  fmov.s fr3,@(r0,r15) */
        wrf32(r0 + r15, fr3);
        if (t) {
            /* 8c06f844  mov.l @r15,r2 */
            r2 = rd32(r15);
            /* 8c06f846  mov #76,r0 */
            /* 8c06f848  mov.l @(4,r15),r1 */
            r1 = rd32(r15 + 4u);
            /* 8c06f84a  mov.l @(r0,r2),r2 */
            r2 = rd32(r2 + 0x4cu);
            /* 8c06f84c  fldi0 fr2 */
            fr2 = 0.0f;
            /* 8c06f84e  sub r2,r1 */
            r1 -= r2;
            /* 8c06f850  lds r1,fpul */
            /* 8c06f852  float fpul,fr3 */
            fr3 = (f32)(s32)r1;
            /* 8c06f854  fcmp/gt fr3,fr2 */
            t = fr2 > fr3;
            /* 8c06f856  bf/s 0x8c06f864; 8c06f858  fmov fr3,fr4 */
            fr4 = fr3;
            if (!t) {
                /* 8c06f864  fmov fr4,fr3 */
                fr3 = fr4;
            } else {
                /* 8c06f85a  mova @(0x8c06f8cc),r0 */
                /* 8c06f85c  fmov fr4,fr3 */
                fr3 = fr4;
                /* 8c06f85e  fmov.s @r0,fr1 */
                fr1 = rdf32(0x8c06f8ccu);
                /* 8c06f860  bra 0x8c06f866; 8c06f862  fadd fr1,fr3 */
                fr3 = fr3 + fr1;
            }
            /* 8c06f866  mov #12,r0 */
            r0 = 0xcu;
            /* 8c06f868  fldi1 fr2 */
            fr2 = 1.0f;
            /* 8c06f86a  fmov.s fr3,@(r0,r15) */
            wrf32(r0 + r15, fr3);
            /* 8c06f86c  mov #52,r0 */
            /* 8c06f86e  mov.l @r15,r3 */
            r3 = rd32(r15);
            /* 8c06f870  mov #1,r11 */
            r11 = 0x1u;
            /* 8c06f872  mov.l @(0x8c06f8d0),r12 */
            r12 = 0x8c0500eau;
            /* 8c06f874  mov #-2,r8 */
            r8 = 0xfffffffeu;
            /* 8c06f876  fmov.s @(r0,r3),fr3 */
            fr3 = rdf32(r3 + 0x34u);
            /* 8c06f878  mov #2,r9 */
            r9 = 0x2u;
            /* 8c06f87a  mov.l @(0x8c06f8d4),r13 */
            r13 = 0x8c05034cu;
            /* 8c06f87c  mov #8,r10 */
            r10 = 0x8u;
            /* 8c06f87e  fneg fr3 */
            /* 8c06f880  fmov fr3,fr4 */
            /* 8c06f882  fadd fr2,fr4 */
            fr4 = ((-fr3)) + fr2;
            for (;;) {
                /* 8c06f884  mov.l @r15,r5 */
                r5 = rd32(r15);
                /* 8c06f886  mov #72,r0 */
                /* 8c06f888  mov.w @(0x8c06f8c2),r4 */
                r4 = 0x5f4u;
                /* 8c06f88a  mov.l @(r0,r5),r5 */
                /* 8c06f88c  add #8,r5 */
                r5 = rd32(r5 + 0x48u) + 8u;
                /* 8c06f88e  bsr 0x8c06f6de; 8c06f890  add r15,r4 */
                r4 += r15;
                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = fr4;
                r0 = tc_call(0x8c06f6deu, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                /* 8c06f892  mov.l @r15,r2 */
                /* 8c06f894  mov.l @r2,r3 */
                r3 = rd32(rd32(r15));
                /* 8c06f896  tst r11,r3 */
                /* 8c06f898  bt 0x8c06f8d8 */
                if ((r3 & r11) != 0) {
                    /* 8c06f89a  mov.l @r15,r4 */
                    r4 = rd32(r15);
                    /* 8c06f89c  mov.l @r4,r3 */
                    /* 8c06f89e  or r9,r3 */
                    /* 8c06f8a0  mov r3,r2 */
                    /* 8c06f8a2  and r8,r2 */
                    r2 = (rd32(r4) | r9) & r8;
                    /* 8c06f8a4  mov r2,r3 */
                    /* 8c06f8a6  tst r10,r3 */
                    t = (r2 & r10) == 0;
                    /* 8c06f8a8  mov.l r2,@r4 */
                    wr32(r4, r2);
                    /* 8c06f8aa  bt 0x8c06f8d8 */
                    if (!t) {
                        /* 8c06f8ac  mov.l @r15,r3 */
                        r3 = rd32(r15);
                        /* 8c06f8ae  mov #-9,r2 */
                        /* 8c06f8b0  mov.l @r3,r0 */
                        /* 8c06f8b2  or #0x10,r0 */
                        /* 8c06f8b4  mov.l r0,@r3 */
                        wr32(r3, (rd32(r3) | 0x10u));
                        /* 8c06f8b6  mov.l @r15,r3 */
                        r3 = rd32(r15);
                        /* 8c06f8b8  mov.l @r3,r1 */
                        /* 8c06f8ba  and r2,r1 */
                        /* 8c06f8bc  mov.l r1,@r3 */
                        wr32(r3, (rd32(r3) & 0xfffffff7u));
                        /* 8c06f8be  bra 0x8c06faa4; 8c06f8c0  nop */
                        break;
                    }
                }
                /* 8c06f8d8  mov.l @r15,r5 */
                r5 = rd32(r15);
                /* 8c06f8da  mov #88,r0 */
                /* 8c06f8dc  mov.l @(r0,r5),r3 */
                r3 = rd32(r5 + 0x58u);
                /* 8c06f8de  lds r3,fpul */
                fpul = r3;
                /* 8c06f8e0  cmp/pz r3 */
                t = (s32)r3 >= 0;
                /* 8c06f8e2  bt/s 0x8c06f8ee; 8c06f8e4  float fpul,fr3 */
                fr3 = (f32)(s32)fpul;
                if (!t) {
                    /* 8c06f8e6  mov.l @(0x8c06fa3c),r2 */
                    /* 8c06f8e8  lds r2,fpul */
                    /* 8c06f8ea  fsts fpul,fr2 */
                    /* 8c06f8ec  fadd fr2,fr3 */
                    fr3 = fr3 + u2f(0x4f800000u);
                }
                /* 8c06f8ee  mov #12,r0 */
                /* 8c06f8f0  fmov.s @(r0,r15),fr2 */
                fr2 = rdf32(r15 + 0xcu);
                /* 8c06f8f2  mov #12,r0 */
                r0 = 0xcu;
                /* 8c06f8f4  fsub fr3,fr2 */
                fr2 = fr2 - fr3;
                /* 8c06f8f6  fmov.s fr2,@(r0,r15) */
                wrf32(r0 + r15, fr2);
                /* 8c06f8f8  mov #64,r0 */
                /* 8c06f8fa  mov.l @(r0,r5),r4 */
                r4 = rd32(r5 + 0x40u);
                /* 8c06f8fc  mov #72,r0 */
                /* 8c06f8fe  mov.l @(r0,r5),r3 */
                /* 8c06f900  mov #64,r0 */
                /* 8c06f902  mov.l r3,@(r0,r5) */
                wr32(r5 + 0x40u, rd32(r5 + 0x48u));
                /* 8c06f904  mov #72,r0 */
                /* 8c06f906  mov.l r4,@(r0,r5) */
                wr32(r5 + 0x48u, r4);
                /* 8c06f908  mov.w @(0x8c06fa36),r0 */
                /* 8c06f90a  mov.l @(r0,r5),r3 */
                /* 8c06f90c  tst r3,r3 */
                /* 8c06f90e  bf 0x8c06f978 */
                if (rd32(r5 + 0x930u) != 0) {
                    /* 8c06f978  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06f97a  mov #80,r0 */
                    /* 8c06f97c  mov.l r3,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r3);
                    /* 8c06f97e  mov.l @(4,r15),r5 */
                    r5 = rd32(r15 + 4u);
                    /* 8c06f980  mov.l @(4,r15),r4 */
                    r4 = rd32(r15 + 4u);
                    /* 8c06f982  mov.l @(r0,r5),r5 */
                    r5 = rd32(r5 + 0x50u);
                    /* 8c06f984  mov #92,r0 */
                    r0 = 0x5cu;
                    /* 8c06f986  jsr @r13; 8c06f988  mov.l @(r0,r4),r4 */
                    r4 = rd32(r0 + r4);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r13, &a);
                    r13 = sh4_r(13);
                    /* 8c06f98a  mov.l @r15+,r3 */
                    r3 = rd32(r15);
                    r15 += 4u;
                    /* 8c06f98c  mov.l @r3,r2 */
                    /* 8c06f98e  or r0,r2 */
                    /* 8c06f990  mov.l r2,@r3 */
                    wr32(r3, (rd32(r3) | r0));
                    /* 8c06f992  mov #80,r0 */
                    /* 8c06f994  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06f996  mov.l r3,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r3);
                    /* 8c06f998  mov.l @(4,r15),r5 */
                    r5 = rd32(r15 + 4u);
                    /* 8c06f99a  mov.l @(4,r15),r4 */
                    r4 = rd32(r15 + 4u);
                    /* 8c06f99c  mov.l @(r0,r5),r5 */
                    r5 = rd32(r5 + 0x50u);
                    /* 8c06f99e  mov.w @(0x8c06fa36),r0 */
                    r0 = 0x930u;
                    /* 8c06f9a0  jsr @r13; 8c06f9a2  mov.l @(r0,r4),r4 */
                    r4 = rd32(r0 + r4);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r13, &a);
                    r12 = sh4_r(12);
                    /* 8c06f9a4  mov.l @r15+,r3 */
                    r3 = rd32(r15);
                    r15 += 4u;
                    /* 8c06f9a6  mov.w @(0x8c06fa38),r6 */
                    /* 8c06f9a8  mov.l @r3,r2 */
                    r2 = rd32(r3);
                    /* 8c06f9aa  add r15,r6 */
                    r6 = 0x304u + r15;
                    /* 8c06f9ac  or r0,r2 */
                    r2 |= r0;
                    /* 8c06f9ae  mov #84,r0 */
                    /* 8c06f9b0  mov.l r2,@r3 */
                    wr32(r3, r2);
                    /* 8c06f9b2  mov.l @r15,r5 */
                    r5 = rd32(r15);
                    /* 8c06f9b4  mov.l @r15,r4 */
                    r4 = rd32(r15);
                    /* 8c06f9b6  mov.l @(r0,r5),r5 */
                    r5 = rd32(r5 + 0x54u);
                    /* 8c06f9b8  mov #92,r0 */
                    r0 = 0x5cu;
                    /* 8c06f9ba  jsr @r12; 8c06f9bc  mov.l @(r0,r4),r4 */
                    r4 = rd32(r0 + r4);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r12, &a);
                    r12 = sh4_r(12);
                    /* 8c06f9be  mov.l r0,@(16,r15) */
                    wr32(r15 + 16u, r0);
                    /* 8c06f9c0  mov #84,r0 */
                    /* 8c06f9c2  mov.l @r15,r5 */
                    r5 = rd32(r15);
                    /* 8c06f9c4  mov r15,r6 */
                    /* 8c06f9c6  mov.l @r15,r4 */
                    r4 = rd32(r15);
                    /* 8c06f9c8  add #20,r6 */
                    r6 = r15 + 20u;
                    /* 8c06f9ca  mov.l @(r0,r5),r5 */
                    r5 = rd32(r5 + 0x54u);
                    /* 8c06f9cc  mov.w @(0x8c06fa36),r0 */
                    r0 = 0x930u;
                    /* 8c06f9ce  jsr @r12; 8c06f9d0  mov.l @(r0,r4),r4 */
                    r4 = rd32(r0 + r4);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r12, &a);
                    /* 8c06f9d2  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06f9d4  mov #84,r0 */
                    /* 8c06f9d6  mov r3,r2 */
                    /* 8c06f9d8  mov.l @(r0,r2),r1 */
                    /* 8c06f9da  mov #80,r0 */
                    /* 8c06f9dc  mov.l r1,@(r0,r3) */
                    wr32(r3 + 0x50u, rd32(r3 + 0x54u));
                    /* 8c06f9de  mov #84,r0 */
                    /* 8c06f9e0  mov.l @(16,r15),r2 */
                    /* 8c06f9e2  mov.l @r15,r3 */
                    /* 8c06f9e4  mov.l r2,@(r0,r3) */
                    wr32(rd32(r15) + 0x54u, rd32(r15 + 16u));
                    /* 8c06f9e6  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06f9e8  mov.w @(0x8c06fa3a),r0 */
                    /* 8c06f9ea  mov r3,r2 */
                    /* 8c06f9ec  fmov.s @(r0,r2),fr5 */
                    fr5 = rdf32(r3 + 0x934u);
                    /* 8c06f9ee  mov.w @(0x8c06fa38),r0 */
                    /* 8c06f9f0  mov.l @(r0,r15),r1 */
                    r1 = rd32(r15 + 0x304u);
                    /* 8c06f9f2  lds r1,fpul */
                    fpul = r1;
                    /* 8c06f9f4  cmp/pz r1 */
                    t = (s32)r1 >= 0;
                    /* 8c06f9f6  bt/s 0x8c06fa02; 8c06f9f8  float fpul,fr3 */
                    fr3 = (f32)(s32)fpul;
                    if (!t) {
                        /* 8c06f9fa  mov.l @(0x8c06fa3c),r2 */
                        /* 8c06f9fc  lds r2,fpul */
                        /* 8c06f9fe  fsts fpul,fr2 */
                        /* 8c06fa00  fadd fr2,fr3 */
                        fr3 = fr3 + u2f(0x4f800000u);
                    }
                    /* 8c06fa02  fmov fr5,fr2 */
                    fr2 = fr5;
                    /* 8c06fa04  mov.l @(20,r15),r2 */
                    r2 = rd32(r15 + 20u);
                    /* 8c06fa06  fldi1 fr0 */
                    /* 8c06fa08  fneg fr2 */
                    /* 8c06fa0a  fadd fr0,fr2 */
                    fr2 = (-fr2) + (1.0f);
                    /* 8c06fa0c  lds r2,fpul */
                    fpul = r2;
                    /* 8c06fa0e  cmp/pz r2 */
                    t = (s32)r2 >= 0;
                    /* 8c06fa10  bt/s 0x8c06fa1c; 8c06fa12  float fpul,fr1 */
                    fr1 = (f32)(s32)fpul;
                    if (!t) {
                        /* 8c06fa14  mov.l @(0x8c06fa3c),r1 */
                        /* 8c06fa16  lds r1,fpul */
                        /* 8c06fa18  fsts fpul,fr0 */
                        /* 8c06fa1a  fadd fr0,fr1 */
                        fr1 = fr1 + u2f(0x4f800000u);
                    }
                    /* 8c06fa1c  fmul fr1,fr2 */
                    fr2 = fr2 * fr1;
                    /* 8c06fa1e  fmov fr3,fr0 */
                    fr0 = fr3;
                    /* 8c06fa20  mova @(0x8c06fa40),r0 */
                    /* 8c06fa22  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c06fa40u);
                    /* 8c06fa24  fmac fr0,fr5,fr2 */
                    fr2 = sh4_fmac(fr0, fr5, fr2);
                    /* 8c06fa26  fcmp/gt fr3,fr2 */
                    t = fr2 > fr3;
                    /* 8c06fa28  bf/s 0x8c06fa48; 8c06fa2a  fmov fr2,fr4 */
                    fr4 = fr2;
                    if (!t) {
                        /* 8c06fa48  fmov fr4,fr3 */
                        fr3 = fr4;
                    } else {
                        /* 8c06fa2c  mova @(0x8c06fa44),r0 */
                        /* 8c06fa2e  fmov fr4,fr3 */
                        fr3 = fr4;
                        /* 8c06fa30  fmov.s @r0,fr2 */
                        fr2 = rdf32(0x8c06fa44u);
                        /* 8c06fa32  bra 0x8c06fa4a; 8c06fa34  fadd fr2,fr3 */
                        fr3 = fr3 + fr2;
                    }
                    /* 8c06fa4a  ftrc fr3,fpul */
                    fpul = (u32)sh4_ftrc(fr3);
                    /* 8c06fa4c  mov #88,r0 */
                    /* 8c06fa4e  mov.w @(0x8c06fba6),r6 */
                    /* 8c06fa50  mov r15,r7 */
                    /* 8c06fa52  add #28,r7 */
                    r7 = r15 + 28u;
                    /* 8c06fa54  add r15,r6 */
                    r6 = 0x30cu + r15;
                    /* 8c06fa56  sts fpul,r1 */
                    /* 8c06fa58  mov.l r1,@(r0,r3) */
                    wr32(r3 + 0x58u, fpul);
                    /* 8c06fa5a  mov.w @(0x8c06fba4),r0 */
                    /* 8c06fa5c  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06fa5e  fmov.s @(r0,r3),fr4 */
                    fr4 = rdf32(r3 + 0x934u);
                    /* 8c06fa60  mov #72,r0 */
                    /* 8c06fa62  mov r3,r5 */
                    /* 8c06fa64  mov.l @(r0,r5),r5 */
                    r5 = rd32(r3 + 0x48u);
                    /* 8c06fa66  mov #92,r0 */
                    /* 8c06fa68  mov r3,r4 */
                    /* 8c06fa6a  mov.l @(r0,r4),r4 */
                    r4 = rd32(r3 + 0x5cu);
                    /* 8c06fa6c  add #8,r5 */
                    r5 += 8u;
                    /* 8c06fa6e  mov.l @(0x8c06fbb0),r3 */
                    /* 8c06fa70  jsr @r3; 8c06fa72  mov.l @r4,r4 */
                    r4 = rd32(r4);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(0x8c0510ceu, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c06fa74  mov.w @(0x8c06fba8),r0 */
                    /* 8c06fa76  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06fa78  mov.l @(r0,r15),r2 */
                    /* 8c06fa7a  mov.l @r3,r1 */
                    /* 8c06fa7c  or r2,r1 */
                    /* 8c06fa7e  mov.l r1,@r3 */
                    wr32(r3, (rd32(r3) | rd32(r15 + 0x308u)));
                } else {
                    /* 8c06f910  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06f912  mov #80,r0 */
                    /* 8c06f914  mov.l r3,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r3);
                    /* 8c06f916  mov.l @(4,r15),r5 */
                    r5 = rd32(r15 + 4u);
                    /* 8c06f918  mov.l @(4,r15),r4 */
                    r4 = rd32(r15 + 4u);
                    /* 8c06f91a  mov.l @(r0,r5),r5 */
                    r5 = rd32(r5 + 0x50u);
                    /* 8c06f91c  mov #92,r0 */
                    r0 = 0x5cu;
                    /* 8c06f91e  jsr @r13; 8c06f920  mov.l @(r0,r4),r4 */
                    r4 = rd32(r0 + r4);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r13, &a);
                    r12 = sh4_r(12);
                    /* 8c06f922  mov.l @r15+,r3 */
                    r3 = rd32(r15);
                    r15 += 4u;
                    /* 8c06f924  mov.l @r3,r2 */
                    /* 8c06f926  or r0,r2 */
                    /* 8c06f928  mov.l r2,@r3 */
                    wr32(r3, (rd32(r3) | r0));
                    /* 8c06f92a  mov #84,r0 */
                    /* 8c06f92c  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06f92e  mov r3,r2 */
                    /* 8c06f930  mov.l @(r0,r2),r1 */
                    /* 8c06f932  mov #80,r0 */
                    /* 8c06f934  mov.l r1,@(r0,r3) */
                    wr32(r3 + 0x50u, rd32(r3 + 0x54u));
                    /* 8c06f936  mov #84,r2 */
                    /* 8c06f938  mov.l @r15,r3 */
                    /* 8c06f93a  mov #72,r0 */
                    /* 8c06f93c  add r3,r2 */
                    r2 = 0x54u + rd32(r15);
                    /* 8c06f93e  mov.l r2,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r2);
                    /* 8c06f940  mov.l @(4,r15),r6 */
                    r6 = rd32(r15 + 4u);
                    /* 8c06f942  mov.l @(4,r15),r5 */
                    r5 = rd32(r15 + 4u);
                    /* 8c06f944  mov.l @(r0,r6),r6 */
                    r6 = rd32(r6 + 0x48u);
                    /* 8c06f946  mov #84,r0 */
                    /* 8c06f948  mov.l @(4,r15),r4 */
                    r4 = rd32(r15 + 4u);
                    /* 8c06f94a  mov.l @(r0,r5),r5 */
                    r5 = rd32(r5 + 0x54u);
                    /* 8c06f94c  mov #92,r0 */
                    r0 = 0x5cu;
                    /* 8c06f94e  jsr @r12; 8c06f950  mov.l @(r0,r4),r4 */
                    r4 = rd32(r0 + r4);
                    a.r[0] = r4;
                    a.r[1] = r5;
                    a.r[2] = r6;
                    a.r[3] = r7;
                    a.fr[0] = fr4;
                    r0 = tc_call(r12, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c06f952  mov.l @r15+,r1 */
                    r1 = rd32(r15);
                    r15 += 4u;
                    /* 8c06f954  mov.l r0,@r1 */
                    wr32(r1, r0);
                    /* 8c06f956  mov #72,r0 */
                    /* 8c06f958  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06f95a  mov r3,r2 */
                    /* 8c06f95c  mov.l @(r0,r2),r1 */
                    /* 8c06f95e  mov #88,r0 */
                    /* 8c06f960  mov.l @r1,r2 */
                    /* 8c06f962  mov.l r2,@(r0,r3) */
                    wr32(r3 + 0x58u, rd32(rd32(r3 + 0x48u)));
                    /* 8c06f964  mov #72,r0 */
                    /* 8c06f966  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c06f968  mov r3,r2 */
                    /* 8c06f96a  mov.l @(r0,r2),r1 */
                    /* 8c06f96c  mov.l @(4,r1),r2 */
                    /* 8c06f96e  mov.l @r3,r1 */
                    /* 8c06f970  or r2,r1 */
                    /* 8c06f972  mov.l r1,@r3 */
                    wr32(r3, (rd32(r3) | rd32(rd32(r3 + 0x48u) + 4u)));
                    /* 8c06f974  bra 0x8c06fa80; 8c06f976  nop */
                }
                /* 8c06fa80  mov.l @r15,r3 */
                r3 = rd32(r15);
                /* 8c06fa82  mov #88,r0 */
                /* 8c06fa84  fldi1 fr4 */
                fr4 = 1.0f;
                /* 8c06fa86  mov.l @(r0,r3),r2 */
                r2 = rd32(r3 + 0x58u);
                /* 8c06fa88  lds r2,fpul */
                fpul = r2;
                /* 8c06fa8a  cmp/pz r2 */
                t = (s32)r2 >= 0;
                /* 8c06fa8c  bt/s 0x8c06fa98; 8c06fa8e  float fpul,fr3 */
                fr3 = (f32)(s32)fpul;
                if (!t) {
                    /* 8c06fa90  mov.l @(0x8c06fbb4),r1 */
                    /* 8c06fa92  lds r1,fpul */
                    /* 8c06fa94  fsts fpul,fr2 */
                    /* 8c06fa96  fadd fr2,fr3 */
                    fr3 = fr3 + u2f(0x4f800000u);
                }
                /* 8c06fa98  mov #12,r0 */
                /* 8c06fa9a  fmov.s @(r0,r15),fr2 */
                /* 8c06fa9c  fcmp/gt fr3,fr2 */
                /* 8c06fa9e  bf 0x8c06faa4 */
                if (!(rdf32(r15 + 0xcu) > fr3)) break;
                /* 8c06faa0  bra 0x8c06f884; 8c06faa2  nop */
            }
            /* 8c06faa4  mov.l @r15,r3 */
            r3 = rd32(r15);
            /* 8c06faa6  mov.l @r3,r0 */
            /* 8c06faa8  or #0x04,r0 */
            /* 8c06faaa  mov.l r0,@r3 */
            wr32(r3, (rd32(r3) | 0x04u));
            /* 8c06faac  mov.l @r15,r0 */
            /* 8c06faae  mov.l @r0,r0 */
            r0 = rd32(rd32(r15));
            /* 8c06fab0  tst #0x10,r0 */
            /* 8c06fab2  bt 0x8c06facc */
            if ((r0 & 0x10u) == 0) {
                /* 8c06facc  mov.l @r15,r2 */
                r2 = rd32(r15);
                /* 8c06face  mov #88,r0 */
                /* 8c06fad0  fldi0 fr2 */
                fr2 = 0.0f;
                /* 8c06fad2  mov.l @(r0,r2),r3 */
                /* 8c06fad4  lds r3,fpul */
                /* 8c06fad6  float fpul,fr3 */
                fr3 = (f32)(s32)rd32(r2 + 0x58u);
                /* 8c06fad8  fcmp/gt fr3,fr2 */
                t = fr2 > fr3;
                /* 8c06fada  bf/s 0x8c06fae8; 8c06fadc  fmov fr3,fr5 */
                fr5 = fr3;
                if (!t) {
                    /* 8c06fae8  fmov fr5,fr4 */
                    fr4 = fr5;
                } else {
                    /* 8c06fade  mova @(0x8c06fbb4),r0 */
                    /* 8c06fae0  fmov fr5,fr4 */
                    fr4 = fr5;
                    /* 8c06fae2  fmov.s @r0,fr3 */
                    fr3 = rdf32(0x8c06fbb4u);
                    /* 8c06fae4  bra 0x8c06faea; 8c06fae6  fadd fr3,fr4 */
                    fr4 = fr4 + fr3;
                }
                /* 8c06faea  mov #12,r0 */
                /* 8c06faec  mov.l @(0x8c06fbb8),r1 */
                /* 8c06faee  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0xcu);
                /* 8c06faf0  mov #8,r0 */
                r0 = 0x8u;
                /* 8c06faf2  lds r1,fpul */
                fpul = 0x4f000000u;
                /* 8c06faf4  fdiv fr4,fr3 */
                fr3 = fr3 / fr4;
                /* 8c06faf6  fsts fpul,fr2 */
                fr2 = u2f(fpul);
                /* 8c06faf8  fmul fr3,fr4 */
                fr4 = fr4 * fr3;
                /* 8c06fafa  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
                /* 8c06fafc  fcmp/gt fr4,fr2 */
                t = fr2 > fr4;
                /* 8c06fafe  bt/s 0x8c06fb06; 8c06fb00  mov.l @r15,r3 */
                r3 = rd32(r15);
                if (!t) {
                    /* 8c06fb02  fadd fr2,fr2 */
                    /* 8c06fb04  fsub fr2,fr4 */
                    fr4 = fr4 - (fr2 + fr2);
                }
                /* 8c06fb06  ftrc fr4,fpul */
                fpul = (u32)sh4_ftrc(fr4);
                /* 8c06fb08  mov.l @(4,r15),r0 */
                r0 = rd32(r15 + 4u);
                /* 8c06fb0a  mov #76,r1 */
                /* 8c06fb0c  fldi0 fr3 */
                fr3 = 0.0f;
                /* 8c06fb0e  add r3,r1 */
                r1 = 0x4cu + r3;
                /* 8c06fb10  sts fpul,r2 */
                r2 = fpul;
                /* 8c06fb12  sub r2,r0 */
                r0 -= r2;
                /* 8c06fb14  mov.l r0,@r1 */
                wr32(r1, r0);
                /* 8c06fb16  mov #52,r0 */
                r0 = 0x34u;
                /* 8c06fb18  mov.l @r15,r3 */
                r3 = rd32(r15);
                /* 8c06fb1a  fmov.s fr3,@(r0,r3) */
                wrf32(r0 + r3, fr3);
            } else {
                /* 8c06fab4  mov.l @(4,r15),r3 */
                r3 = rd32(r15 + 4u);
                /* 8c06fab6  mov #76,r0 */
                /* 8c06fab8  mov.l @r15,r4 */
                r4 = rd32(r15);
                /* 8c06faba  fldi1 fr3 */
                fr3 = 1.0f;
                /* 8c06fabc  mov.l r3,@(r0,r4) */
                wr32(r4 + 0x4cu, r3);
                /* 8c06fabe  mov #8,r0 */
                r0 = 0x8u;
                /* 8c06fac0  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
                /* 8c06fac2  mov #52,r0 */
                r0 = 0x34u;
                /* 8c06fac4  fmov.s fr3,@(r0,r4) */
                wrf32(r0 + r4, fr3);
                /* 8c06fac6  mov #88,r0 */
                r0 = 0x58u;
                /* 8c06fac8  bra 0x8c06fb1c; 8c06faca  mov.l r11,@(r0,r4) */
                wr32(r0 + r4, r11);
            }
        } else {
            /* 8c06f840  bra 0x8c06fb1c; 8c06f842  nop */
        }
        /* 8c06fb1c  mov #8,r0 */
        /* 8c06fb1e  mov.l @r15,r13 */
        r13 = rd32(r15);
        /* 8c06fb20  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0x8u);
        /* 8c06fb22  mov #72,r0 */
        /* 8c06fb24  mov.l @(r0,r13),r7 */
        r7 = rd32(r13 + 0x48u);
        /* 8c06fb26  mov #64,r0 */
        /* 8c06fb28  mov.l @(r0,r13),r6 */
        r6 = rd32(r13 + 0x40u);
        /* 8c06fb2a  mov #68,r0 */
        /* 8c06fb2c  mov.l @(r0,r13),r5 */
        r5 = rd32(r13 + 0x44u);
        /* 8c06fb2e  mov #92,r0 */
        /* 8c06fb30  mov.l @(r0,r13),r4 */
        r4 = rd32(r13 + 0x5cu);
        /* 8c06fb32  add #8,r6 */
        r6 += 8u;
        /* 8c06fb34  mov.l @(0x8c06fbbc),r3 */
        /* 8c06fb36  add #8,r7 */
        r7 += 8u;
        /* 8c06fb38  add #8,r5 */
        r5 += 8u;
        /* 8c06fb3a  jsr @r3; 8c06fb3c  mov.l @r4,r4 */
        r4 = rd32(r4);
        sh4_set_r(13, r13);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c051084u, &a);
        r13 = sh4_r(13);
        /* 8c06fb3e  mov #52,r0 */
        /* 8c06fb40  mov.w @(0x8c06fbaa),r4 */
        r4 = 0x5f4u;
        /* 8c06fb42  fmov.s @(r0,r13),fr3 */
        fr3 = rdf32(r13 + 0x34u);
        /* 8c06fb44  mov #8,r0 */
        /* 8c06fb46  fmov.s @(r0,r15),fr4 */
        fr4 = rdf32(r15 + 0x8u);
        /* 8c06fb48  mov #72,r0 */
        /* 8c06fb4a  mov.l @(r0,r13),r5 */
        r5 = rd32(r13 + 0x48u);
        /* 8c06fb4c  fsub fr3,fr4 */
        fr4 = fr4 - fr3;
        /* 8c06fb4e  add #8,r5 */
        r5 += 8u;
        /* 8c06fb50  bsr 0x8c06f6de; 8c06fb52  add r15,r4 */
        r4 += r15;
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c06f6deu, &a);
        r13 = sh4_r(13);
        /* 8c06fb54  mov.w @(0x8c06fbaa),r2 */
        /* 8c06fb56  mov #8,r0 */
        /* 8c06fb58  add r15,r2 */
        r2 = 0x5f4u + r15;
        /* 8c06fb5a  mov.l @(4,r2),r1 */
        r1 = rd32(r2 + 4u);
        /* 8c06fb5c  mov.l @r2,r3 */
        /* 8c06fb5e  mov.l r3,@(4,r13) */
        wr32(r13 + 4u, rd32(r2));
        /* 8c06fb60  mov.l r1,@(8,r13) */
        wr32(r13 + 8u, r1);
        /* 8c06fb62  mov.l @(12,r2),r1 */
        r1 = rd32(r2 + 12u);
        /* 8c06fb64  mov.l @(8,r2),r3 */
        /* 8c06fb66  mov.l r3,@(12,r13) */
        wr32(r13 + 12u, rd32(r2 + 8u));
        /* 8c06fb68  mov.l r1,@(16,r13) */
        wr32(r13 + 16u, r1);
        /* 8c06fb6a  mov.l @(20,r2),r1 */
        r1 = rd32(r2 + 20u);
        /* 8c06fb6c  mov.l @(16,r2),r3 */
        /* 8c06fb6e  mov.l r3,@(20,r13) */
        wr32(r13 + 20u, rd32(r2 + 16u));
        /* 8c06fb70  mov.l r1,@(24,r13) */
        wr32(r13 + 24u, r1);
        /* 8c06fb72  mov.l @(28,r2),r1 */
        r1 = rd32(r2 + 28u);
        /* 8c06fb74  mov.l @(24,r2),r3 */
        /* 8c06fb76  mov.l r3,@(28,r13) */
        wr32(r13 + 28u, rd32(r2 + 24u));
        /* 8c06fb78  mov.l r1,@(32,r13) */
        wr32(r13 + 32u, r1);
        /* 8c06fb7a  mov.l @(36,r2),r1 */
        r1 = rd32(r2 + 36u);
        /* 8c06fb7c  mov.l @(32,r2),r3 */
        /* 8c06fb7e  mov.l r3,@(36,r13) */
        wr32(r13 + 36u, rd32(r2 + 32u));
        /* 8c06fb80  mov.l r1,@(40,r13) */
        wr32(r13 + 40u, r1);
        /* 8c06fb82  mov.l @(44,r2),r1 */
        r1 = rd32(r2 + 44u);
        /* 8c06fb84  mov.l @(40,r2),r3 */
        /* 8c06fb86  mov.l r3,@(44,r13) */
        wr32(r13 + 44u, rd32(r2 + 40u));
        /* 8c06fb88  mov.l r1,@(48,r13) */
        wr32(r13 + 48u, r1);
        /* 8c06fb8a  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x8u);
        /* 8c06fb8c  mov #52,r0 */
        r0 = 0x34u;
        /* 8c06fb8e  fmov.s fr3,@(r0,r13) */
        wrf32(r0 + r13, fr3);
    } else {
        /* 8c06f7aa  mov.l @(0x8c06f7e0),r3 */
        /* 8c06f7ac  mov.l @r15,r4 */
        r4 = rd32(r15);
        /* 8c06f7ae  fldi1 fr4 */
        fr4 = 1.0f;
        /* 8c06f7b0  jsr @r3; 8c06f7b2  add #4,r4 */
        r4 += 4u;
        a.r[0] = r4;
        a.r[1] = 0;
        a.r[2] = 0;
        a.r[3] = 0;
        a.fr[0] = fr4;
        r0 = tc_call(0x8c0622f6u, &a);
        /* 8c06f7b4  mov.l @r15,r5 */
        r5 = rd32(r15);
        /* 8c06f7b6  mov #76,r0 */
        /* 8c06f7b8  fldi0 fr4 */
        fr4 = 0.0f;
        /* 8c06f7ba  add #40,r5 */
        r5 += 40u;
        /* 8c06f7bc  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c06f7be  mov r5,r4 */
        /* 8c06f7c0  add #8,r4 */
        r4 = r5 + 8u;
        /* 8c06f7c2  fmov.s fr4,@r5 */
        wrf32(r5, fr4);
        /* 8c06f7c4  fmov.s fr4,@r4 */
        wrf32(r4, fr4);
        /* 8c06f7c6  fmov.s fr4,@-r4 */
        r4 -= 4u;
        wrf32(r4, fr4);
        /* 8c06f7c8  mov.l @r15,r2 */
        /* 8c06f7ca  mov.l @(4,r15),r3 */
        /* 8c06f7cc  mov.l r3,@(r0,r2) */
        wr32(rd32(r15) + 0x4cu, rd32(r15 + 4u));
        /* 8c06f7ce  mov #52,r0 */
        r0 = 0x34u;
        /* 8c06f7d0  mov.l @r15,r2 */
        r2 = rd32(r15);
        /* 8c06f7d2  bra 0x8c06fb90; 8c06f7d4  fmov.s fr3,@(r0,r2) */
        wrf32(r0 + r2, fr3);
    }
    /* 8c06fb90  mov.w @(0x8c06fbac),r1 */
    /* 8c06fb92  add r1,r15 */
    r15 += 0x624u;
    /* 8c06fb94  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c06fb96  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c06fb98  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c06fb9a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c06fb9c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c06fb9e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c06fba0  rts; 8c06fba2  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
