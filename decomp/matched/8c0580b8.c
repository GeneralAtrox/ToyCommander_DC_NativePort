#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }
static u32 f2u(f32 x) { union { u32 u; f32 f; } v; v.f = x; return v.u; }

u32 fn_8c0580b8(u32 param_r5, f32 param_r7)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r5 = (u32)param_r5;
    r7 = f2u(param_r7);
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c0580b8  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0580ba  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0580bc  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0580be  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c0580c0  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c0580c2  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c0580c4  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0580c6  add #-44,r15 */
    r15 -= 44u;
    /* 8c0580c8  mov.l @(0x8c058110),r2 */
    /* 8c0580ca  mov.l r5,@(40,r15) */
    wr32(r15 + 40u, r5);
    /* 8c0580cc  mov.l r7,@(20,r15) */
    wr32(r15 + 20u, r7);
    /* 8c0580ce  mov.l @r2,r3 */
    r3 = rd32(0x8c0fc468u);
    /* 8c0580d0  jsr @r3; 8c0580d2  nop */
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    r0 = tc_call(r3, &a);
    /* 8c0580d4  mov.l @(0x8c05811c),r11 */
    r11 = 0x8c0fc430u;
    /* 8c0580d6  mov.l r0,@(32,r15) */
    wr32(r15 + 32u, r0);
    /* 8c0580d8  mova @(0x8c058120),r0 */
    /* 8c0580da  mov.l @(0x8c058118),r12 */
    r12 = 0x8c0fc5dcu;
    /* 8c0580dc  mov.l @(0x8c058114),r2 */
    /* 8c0580de  mov.l @(0x8c058124),r5 */
    r5 = 0x8c0a092cu;
    /* 8c0580e0  mov.l @r2,r3 */
    /* 8c0580e2  mov.l r3,@(36,r15) */
    wr32(r15 + 36u, rd32(0x8c0a77f8u));
    /* 8c0580e4  fmov.s @r0,fr3 */
    /* 8c0580e6  fmov.s @r11,fr2 */
    /* 8c0580e8  mov.w @(0x8c05810c),r0 */
    /* 8c0580ea  fadd fr3,fr2 */
    fr2 = rdf32(0x8c0fc430u) + rdf32(0x8c058120u);
    /* 8c0580ec  mov.l @(0x8c058128),r3 */
    /* 8c0580ee  fmov.s @(r0,r12),fr1 */
    fr1 = rdf32(0x8c0fcdf8u);
    /* 8c0580f0  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc(fr2);
    /* 8c0580f2  sts fpul,r6 */
    /* 8c0580f4  lds r6,fpul */
    /* 8c0580f6  float fpul,fr2 */
    /* 8c0580f8  fdiv fr1,fr2 */
    /* 8c0580fa  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc((((f32)(s32)fpul) / fr1));
    /* 8c0580fc  sts fpul,r6 */
    r6 = fpul;
    /* 8c0580fe  jsr @r3; 8c058100  mov.l @(40,r15),r4 */
    r4 = rd32(r15 + 40u);
    sh4_set_r(11, r11); sh4_set_r(12, r12);
    a.r[0] = r4;
    a.r[1] = 0x8c0a092cu;
    a.r[2] = r6;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.fr[4] = 0;
    r0 = tc_call(0x8c06e6f0u, &a);
    r11 = sh4_r(11); r12 = sh4_r(12);
    /* 8c058102  mov r0,r13 */
    r13 = r0;
    /* 8c058104  tst r13,r13 */
    /* 8c058106  bf 0x8c05812c */
    if (r0 != 0) {
        /* 8c05812c  mov.l @(12,r13),r3 */
        r3 = rd32(r13 + 12u);
        /* 8c05812e  mova @(0x8c05820c),r0 */
        /* 8c058130  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c05820cu);
        /* 8c058132  lds r3,fpul */
        fpul = r3;
        /* 8c058134  cmp/pz r3 */
        t = (s32)r3 >= 0;
        /* 8c058136  bt/s 0x8c058142; 8c058138  float fpul,fr3 */
        fr3 = (f32)(s32)fpul;
        if (!t) {
            /* 8c05813a  mov.l @(0x8c058210),r2 */
            /* 8c05813c  lds r2,fpul */
            /* 8c05813e  fsts fpul,fr2 */
            /* 8c058140  fadd fr2,fr3 */
            fr3 = fr3 + u2f(0x4f800000u);
        }
        /* 8c058142  mov.w @(0x8c058206),r0 */
        /* 8c058144  mov.l @(8,r13),r4 */
        r4 = rd32(r13 + 8u);
        /* 8c058146  fmov.s @(r0,r12),fr0 */
        fr0 = rdf32(r12 + 0x81cu);
        /* 8c058148  fmov fr4,fr5 */
        fr5 = fr4;
        /* 8c05814a  cmp/pz r4 */
        t = (s32)r4 >= 0;
        /* 8c05814c  fmac fr0,fr3,fr5 */
        fr5 = sh4_fmac(fr0, fr3, fr5);
        /* 8c05814e  lds r4,fpul */
        fpul = r4;
        /* 8c058150  bt/s 0x8c05815c; 8c058152  float fpul,fr3 */
        fr3 = (f32)(s32)fpul;
        if (!t) {
            /* 8c058154  mov.l @(0x8c058210),r3 */
            /* 8c058156  lds r3,fpul */
            /* 8c058158  fsts fpul,fr2 */
            /* 8c05815a  fadd fr2,fr3 */
            fr3 = fr3 + u2f(0x4f800000u);
        }
        /* 8c05815c  mov r4,r2 */
        /* 8c05815e  add #-1,r2 */
        r2 = r4 - 1u;
        /* 8c058160  lds r2,fpul */
        fpul = r2;
        /* 8c058162  cmp/pz r2 */
        t = (s32)r2 >= 0;
        /* 8c058164  bt/s 0x8c058170; 8c058166  float fpul,fr2 */
        fr2 = (f32)(s32)fpul;
        if (!t) {
            /* 8c058168  mov.l @(0x8c058210),r3 */
            /* 8c05816a  lds r3,fpul */
            /* 8c05816c  fsts fpul,fr1 */
            /* 8c05816e  fadd fr1,fr2 */
            fr2 = fr2 + u2f(0x4f800000u);
        }
        /* 8c058170  mova @(0x8c058214),r0 */
        /* 8c058172  fmov fr5,fr1 */
        fr1 = fr5;
        /* 8c058174  fmov.s @r0,fr0 */
        /* 8c058176  mov.w @(0x8c058208),r0 */
        /* 8c058178  fmul fr0,fr2 */
        /* 8c05817a  fmov.s @(r0,r12),fr0 */
        /* 8c05817c  mova @(0x8c058218),r0 */
        /* 8c05817e  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(rdf32(r12 + 0x820u), fr3, (fr2 * rdf32(0x8c058214u)));
        /* 8c058180  fmov fr4,fr3 */
        /* 8c058182  fmov fr2,fr4 */
        /* 8c058184  fadd fr3,fr4 */
        fr4 = fr2 + fr4;
        /* 8c058186  fmov.s @r11,fr2 */
        fr2 = rdf32(r11);
        /* 8c058188  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c058218u);
        /* 8c05818a  mov #8,r0 */
        r0 = 0x8u;
        /* 8c05818c  fmul fr3,fr1 */
        /* 8c05818e  fmul fr3,fr2 */
        /* 8c058190  fsub fr1,fr2 */
        fr2 = (fr2 * fr3) - (fr1 * fr3);
        /* 8c058192  fmov fr4,fr1 */
        fr1 = fr4;
        /* 8c058194  fmov fr2,fr3 */
        /* 8c058196  fadd fr3,fr5 */
        fr5 = fr5 + fr2;
        /* 8c058198  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c05819a  mov #12,r0 */
        r0 = 0xcu;
        /* 8c05819c  fmov.s fr5,@(r0,r15) */
        wrf32(r0 + r15, fr5);
        /* 8c05819e  mova @(0x8c058218),r0 */
        /* 8c0581a0  fmov.s @r0,fr3 */
        fr3 = rdf32(0x8c058218u);
        /* 8c0581a2  mov #4,r0 */
        /* 8c0581a4  fmov.s @(r0,r11),fr2 */
        /* 8c0581a6  fmul fr3,fr1 */
        /* 8c0581a8  fmul fr3,fr2 */
        /* 8c0581aa  fsub fr1,fr2 */
        fr2 = (rdf32(r11 + 0x4u) * fr3) - (fr1 * fr3);
        /* 8c0581ac  fmov fr2,fr3 */
        fr3 = fr2;
        /* 8c0581ae  fmov.s fr2,@r15 */
        wrf32(r15, fr2);
        /* 8c0581b0  fadd fr3,fr4 */
        fr4 = fr4 + fr3;
        /* 8c0581b2  mov #16,r0 */
        r0 = 0x10u;
        /* 8c0581b4  fmov.s fr4,@(r0,r15) */
        wrf32(r0 + r15, fr4);
        /* 8c0581b6  mov.l @(32,r15),r3 */
        /* 8c0581b8  tst r3,r3 */
        /* 8c0581ba  bt 0x8c0581c4 */
        if (rd32(r15 + 32u) != 0) {
            /* 8c0581bc  mov.l @(0x8c05821c),r2 */
            /* 8c0581be  mov.l @r2,r3 */
            r3 = rd32(0x8c0fc464u);
            /* 8c0581c0  jsr @r3; 8c0581c2  nop */
            sh4_set_r(13, r13);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            r0 = tc_call(r3, &a);
            r13 = sh4_r(13);
        }
        /* 8c0581c4  mov.l @(0x8c058220),r0 */
        /* 8c0581c6  mov #1,r1 */
        /* 8c0581c8  fldi1 fr3 */
        fr3 = 1.0f;
        /* 8c0581ca  mov #0,r8 */
        r8 = 0x0u;
        /* 8c0581cc  mov.l r1,@r0 */
        wr32(0x8c0a77f8u, 0x1u);
        /* 8c0581ce  mov #16,r0 */
        /* 8c0581d0  fmov.s @(r0,r15),fr2 */
        fr2 = rdf32(r15 + 0x10u);
        /* 8c0581d2  mov #24,r0 */
        r0 = 0x18u;
        /* 8c0581d4  fneg fr3 */
        /* 8c0581d6  fadd fr3,fr2 */
        fr2 = fr2 + (-fr3);
        /* 8c0581d8  mov.l @(0x8c058228),r10 */
        r10 = 0x8c0553fcu;
        /* 8c0581da  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        /* 8c0581dc  mova @(0x8c058224),r0 */
        /* 8c0581de  fmov.s @r15,fr0 */
        fr0 = rdf32(r15);
        /* 8c0581e0  fmov.s @r0,fr1 */
        fr1 = rdf32(0x8c058224u);
        /* 8c0581e2  mov #28,r0 */
        r0 = 0x1cu;
        /* 8c0581e4  fadd fr1,fr0 */
        fr0 = fr0 + fr1;
        /* 8c0581e6  fmov.s fr0,@(r0,r15) */
        wrf32(r0 + r15, fr0);
        for (;;) {
            /* 8c0581e8  mov.l @(0x8c05822c),r3 */
            /* 8c0581ea  jsr @r3; 8c0581ec  nop */
            sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
            a.r[0] = 0;
            a.r[1] = 0;
            a.r[2] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.fr[4] = 0;
            r0 = tc_call(0x8c04f1feu, &a);
            r8 = sh4_r(8);
            /* 8c0581ee  mov.l @(20,r15),r2 */
            /* 8c0581f0  tst r2,r2 */
            /* 8c0581f2  bf 0x8c058236 */
            if (rd32(r15 + 20u) == 0) {
                /* 8c0581f4  mov.l @(0x8c058230),r3 */
                /* 8c0581f6  jsr @r3; 8c0581f8  mov #-1,r4 */
                r4 = 0xffffffffu;
                a.r[0] = 0xffffffffu;
                a.r[1] = 0;
                a.r[2] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.fr[4] = 0;
                r0 = tc_call(0x8c081370u, &a);
                r8 = sh4_r(8); r13 = sh4_r(13);
                /* 8c0581fa  tst r0,r0 */
                /* 8c0581fc  bt 0x8c058234 */
                if (r0 == 0) {
                    /* 8c058234  mov #1,r8 */
                    r8 = 0x1u;
                } else {
                    /* 8c0581fe  tst r8,r8 */
                    /* 8c058200  bf 0x8c0582f2 */
                    if (r8 != 0) break;
                    /* 8c058202  bra 0x8c058236; 8c058204  nop */
                }
            }
            /* 8c058236  mov.l @(0x8c058320),r3 */
            /* 8c058238  mov.l @r3,r2 */
            r2 = rd32(0x8c0fc460u);
            /* 8c05823a  jsr @r2; 8c05823c  nop */
            sh4_set_r(8, r8);
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            r0 = tc_call(r2, &a);
            r8 = sh4_r(8); r10 = sh4_r(10); r13 = sh4_r(13);
            /* 8c05823e  tst r0,r0 */
            /* 8c058240  bt 0x8c0581e8 */
            if (r0 != 0) {
                /* 8c058242  mov.l @(0x8c058324),r4 */
                /* 8c058244  jsr @r10; 8c058246  nop */
                a.r[0] = 0x8c0fc51cu;
                a.r[1] = r5;
                a.r[2] = r6;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = fr8;
                r0 = tc_call(r10, &a);
                /* 8c058248  mov #16,r0 */
                /* 8c05824a  mov.l @(0x8c058328),r3 */
                /* 8c05824c  fmov.s @(r0,r15),fr7 */
                fr7 = rdf32(r15 + 0x10u);
                /* 8c05824e  mov #12,r0 */
                /* 8c058250  fmov.s @r15,fr5 */
                fr5 = rdf32(r15);
                /* 8c058252  mov #-1,r4 */
                /* 8c058254  mov.l @(0x8c05832c),r2 */
                /* 8c058256  fmov.s @(r0,r15),fr6 */
                fr6 = rdf32(r15 + 0xcu);
                /* 8c058258  mov #8,r0 */
                r0 = 0x8u;
                /* 8c05825a  fmov.s @r3,fr8 */
                fr8 = rdf32(0x8c0a77a0u);
                /* 8c05825c  jsr @r2; 8c05825e  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r0 + r15);
                a.r[0] = 0xffffffffu;
                a.r[1] = 0;
                a.r[2] = 0;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = fr8;
                r0 = tc_call(0x8c073e28u, &a);
                r10 = sh4_r(10);
                /* 8c058260  mov.l @(0x8c058330),r4 */
                /* 8c058262  jsr @r10; 8c058264  nop */
                a.r[0] = 0x8c0fc59cu;
                a.r[1] = r5;
                a.r[2] = r6;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = fr8;
                r0 = tc_call(r10, &a);
                /* 8c058266  mov #24,r0 */
                /* 8c058268  fmov.s @r15,fr5 */
                fr5 = rdf32(r15);
                /* 8c05826a  fmov.s @(r0,r15),fr7 */
                fr7 = rdf32(r15 + 0x18u);
                /* 8c05826c  mov #12,r0 */
                /* 8c05826e  fmov.s @(r0,r15),fr6 */
                fr6 = rdf32(r15 + 0xcu);
                /* 8c058270  mov #8,r0 */
                /* 8c058272  fldi1 fr3 */
                fr3 = 1.0f;
                /* 8c058274  fldi1 fr2 */
                fr2 = 1.0f;
                /* 8c058276  fadd fr2,fr5 */
                fr5 = fr5 + fr2;
                /* 8c058278  fneg fr3 */
                /* 8c05827a  fadd fr3,fr6 */
                fr6 = fr6 + (-fr3);
                /* 8c05827c  mov.l @(0x8c058338),r3 */
                /* 8c05827e  fmov.s @(r0,r15),fr4 */
                fr4 = rdf32(r15 + 0x8u);
                /* 8c058280  mov.l @(0x8c058334),r4 */
                r4 = 0x7f0000c0u;
                /* 8c058282  jsr @r3; 8c058284  fadd fr2,fr4 */
                fr4 = fr4 + fr2;
                a.r[0] = 0x7f0000c0u;
                a.r[1] = 0;
                a.r[2] = 0;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = 0;
                r0 = tc_call(0x8c0512d0u, &a);
                r11 = sh4_r(11); r13 = sh4_r(13);
                /* 8c058286  mov.l @(0x8c058340),r0 */
                /* 8c058288  mov #-1,r2 */
                /* 8c05828a  mov.l @(0x8c05833c),r3 */
                /* 8c05828c  mov r2,r1 */
                /* 8c05828e  mov #0,r12 */
                r12 = 0x0u;
                /* 8c058290  mov.l r2,@r3 */
                wr32(0x8c0a7844u, 0xffffffffu);
                /* 8c058292  mov r12,r1 */
                /* 8c058294  mov.l r2,@r0 */
                wr32(0x8c0a7848u, 0xffffffffu);
                /* 8c058296  mov #28,r0 */
                /* 8c058298  fmov.s @(r0,r15),fr3 */
                fr3 = rdf32(r15 + 0x1cu);
                /* 8c05829a  mov #4,r0 */
                r0 = 0x4u;
                /* 8c05829c  fmov.s fr3,@(r0,r15) */
                wrf32(r0 + r15, fr3);
                /* 8c05829e  mov.l @(8,r13),r2 */
                /* 8c0582a0  cmp/hs r2,r1 */
                /* 8c0582a2  bt 0x8c0582e6 */
                if (0x0u < rd32(r13 + 8u)) {
                    do {
                        /* 8c0582a4  mov.l @(4,r13),r0 */
                        r0 = rd32(r13 + 4u);
                        /* 8c0582a6  mov r12,r9 */
                        /* 8c0582a8  shll2 r9 */
                        r9 = r12 << 2;
                        /* 8c0582aa  fmov.s @r11,fr2 */
                        fr2 = rdf32(r11);
                        /* 8c0582ac  mov.l @(r0,r9),r9 */
                        r9 = rd32(r0 + r9);
                        /* 8c0582ae  mova @(0x8c058344),r0 */
                        /* 8c0582b0  fmov.s @r0,fr3 */
                        /* 8c0582b2  mov.l @(0x8c058348),r3 */
                        /* 8c0582b4  fmul fr3,fr2 */
                        fr2 = fr2 * rdf32(0x8c058344u);
                        /* 8c0582b6  fmov.s fr2,@-r15 */
                        r15 -= 4u;
                        wrf32(r15, fr2);
                        /* 8c0582b8  jsr @r3; 8c0582ba  mov r9,r4 */
                        r4 = r9;
                        sh4_set_r(9, r9); sh4_set_r(12, r12);
                        a.r[0] = r9;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.fr[4] = 0;
                        r0 = tc_call(0x8c056224u, &a);
                        fr0 = u2f(r0);
                        r9 = sh4_r(9);
                        /* 8c0582bc  mova @(0x8c058344),r0 */
                        /* 8c0582be  fmov.s @r15+,fr4 */
                        fr4 = rdf32(r15);
                        r15 += 4u;
                        /* 8c0582c0  fmov.s @r0,fr3 */
                        /* 8c0582c2  mov #4,r0 */
                        /* 8c0582c4  mov.l @(0x8c05834c),r3 */
                        /* 8c0582c6  fmul fr3,fr0 */
                        fr0 = fr0 * rdf32(0x8c058344u);
                        /* 8c0582c8  fmov.s @(r0,r15),fr5 */
                        fr5 = rdf32(r15 + 0x4u);
                        /* 8c0582ca  fsub fr0,fr4 */
                        fr4 = fr4 - fr0;
                        /* 8c0582cc  jsr @r3; 8c0582ce  mov r9,r4 */
                        r4 = r9;
                        a.r[0] = r9;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        a.fr[2] = 0;
                        a.fr[3] = 0;
                        a.fr[4] = 0;
                        r0 = tc_call(0x8c055e9au, &a);
                        r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c0582d0  mova @(0x8c058350),r0 */
                        /* 8c0582d2  fmov.s @r0,fr3 */
                        fr3 = rdf32(0x8c058350u);
                        /* 8c0582d4  mov #4,r0 */
                        /* 8c0582d6  fmov.s @(r0,r15),fr2 */
                        fr2 = rdf32(r15 + 0x4u);
                        /* 8c0582d8  add #1,r12 */
                        r12 += 1u;
                        /* 8c0582da  mov #4,r0 */
                        r0 = 0x4u;
                        /* 8c0582dc  fadd fr3,fr2 */
                        fr2 = fr2 + fr3;
                        /* 8c0582de  fmov.s fr2,@(r0,r15) */
                        wrf32(r0 + r15, fr2);
                        /* 8c0582e0  mov.l @(8,r13),r3 */
                        /* 8c0582e2  cmp/hs r3,r12 */
                        /* 8c0582e4  bf 0x8c0582a4 */
                    } while (r12 < rd32(r13 + 8u));
                }
                /* 8c0582e6  mov.l @(0x8c058354),r2 */
                /* 8c0582e8  mov.l @r2,r1 */
                r1 = rd32(0x8c0fc464u);
                /* 8c0582ea  jsr @r1; 8c0582ec  nop */
                sh4_set_r(12, r12);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.fr[4] = fr8;
                r0 = tc_call(r1, &a);
                r8 = sh4_r(8); r10 = sh4_r(10); r13 = sh4_r(13);
                /* 8c0582ee  bra 0x8c0581e8; 8c0582f0  nop */
            }
        }
        /* 8c0582f2  mov.l @(0x8c058358),r2 */
        /* 8c0582f4  mov.l @(36,r15),r3 */
        /* 8c0582f6  mov.l r3,@r2 */
        wr32(0x8c0a77f8u, rd32(r15 + 36u));
        /* 8c0582f8  mov.l @(32,r15),r1 */
        /* 8c0582fa  tst r1,r1 */
        /* 8c0582fc  bt 0x8c058306 */
        if (rd32(r15 + 32u) != 0) {
            /* 8c0582fe  mov.l @(0x8c058320),r3 */
            /* 8c058300  mov.l @r3,r1 */
            r1 = rd32(0x8c0fc460u);
            /* 8c058302  jsr @r1; 8c058304  nop */
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.fr[3] = fr7;
            a.fr[4] = fr8;
            r0 = tc_call(r1, &a);
            r13 = sh4_r(13);
        }
        /* 8c058306  mov.l @(0x8c05835c),r2 */
        /* 8c058308  jsr @r2; 8c05830a  mov r13,r4 */
        r4 = r13;
        a.r[0] = r13;
        a.r[1] = 0;
        a.r[2] = 0;
        a.fr[0] = 0;
        a.fr[1] = 0;
        a.fr[2] = 0;
        a.fr[3] = 0;
        a.fr[4] = 0;
        r0 = tc_call(0x8c06e926u, &a);
        r13 = sh4_r(13);
        /* 8c05830c  mov #1,r0 */
        r0 = 0x1u;
    } else {
        /* 8c058108  bra 0x8c05830e; 8c05810a  mov #0,r0 */
        r0 = 0x0u;
    }
    /* 8c05830e  add #44,r15 */
    r15 += 44u;
    /* 8c058310  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c058312  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c058314  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c058316  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c058318  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c05831a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c05831c  rts; 8c05831e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return r0;
}
