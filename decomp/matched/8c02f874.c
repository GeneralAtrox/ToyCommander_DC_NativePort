#include "tc_rt.h"

void fn_8c02f874(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, macl = 0, pr = 0, fpul = 0, arg_s0 = 0, arg_s1 = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)macl; (void)pr; (void)fpul; (void)arg_s0; (void)arg_s1; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7;
    /* 8c02f874  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c02f876  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c02f878  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c02f87a  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c02f87c  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c02f87e  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c02f880  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c02f882  add #-16,r15 */
    r15 -= 16u;
    /* 8c02f884  mov.l @(0x8c02f960),r4 */
    /* 8c02f886  mova @(0x8c02f964),r0 */
    r0 = 0x8c02f964u;
    /* 8c02f888  mov.l @(0x8c02f968),r3 */
    /* 8c02f88a  mov.l @(0x8c02f958),r6 */
    /* 8c02f88c  mov.l @(0x8c02f95c),r5 */
    /* 8c02f88e  jsr @r3; 8c02f890  fmov.s @r0,fr4 */
    fr4 = rdf32(r0);
    a.r[0] = 0xffb9bcdcu;
    a.r[1] = 0xff1031c9u;
    a.r[2] = 0xff04192eu;
    a.r[3] = 0;
    a.fr[0] = fr4;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c028f9au, &a);
    /* 8c02f892  mov.l @(0x8c02f970),r2 */
    /* 8c02f894  mov.l @(0x8c02f96c),r4 */
    /* 8c02f896  jsr @r2; 8c02f898  nop */
    a.r[0] = 0xaaa9u;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.fr[2] = 0;
    a.fr[3] = 0;
    a.s[0] = 0;
    a.s[1] = 0;
    r0 = tc_call(0x8c028e94u, &a);
    /* 8c02f89a  mov.w @(0x8c02f94c),r10 */
    r10 = 0xfa0u;
    /* 8c02f89c  mov #0,r13 */
    r13 = 0x0u;
    /* 8c02f89e  mov.l @(0x8c02f978),r11 */
    r11 = 0xff11429eu;
    /* 8c02f8a0  mov.l @(0x8c02f974),r12 */
    r12 = 0x8c0d0cacu;
    /* 8c02f8a2  bra 0x8c02fa6a; 8c02f8a4  mov #1,r9 */
    r9 = 0x1u;
    while ((s32)r13 < (s32)rd32(0x8c0a5b08u)) {
        /* 8c02fa6a  mov.l @(0x8c02fad4),r3 */
        /* 8c02fa6c  mov.l @r3,r2 */
        /* 8c02fa6e  cmp/ge r2,r13 */
        /* 8c02fa70  bt 0x8c02fa76 */
        /* 8c02fa72  bra 0x8c02f8a6; 8c02fa74  nop */
        /* 8c02f8a6  tst r12,r12 */
        /* 8c02f8a8  bf 0x8c02f8ae */
        if (r12 != 0) {
            /* 8c02f8ae  mov.l @(0x8c02f97c),r3 */
            /* 8c02f8b0  mov.l @r3,r2 */
            /* 8c02f8b2  cmp/eq r13,r2 */
            /* 8c02f8b4  bf 0x8c02f8bc */
            if (rd32(0x8c0a5a78u) != r13) {
                /* 8c02f8bc  mov.w @(0x8c02f94e),r8 */
                r8 = 0xffffe700u;
            } else {
                /* 8c02f8b6  mov.l @(0x8c02f980),r8 */
                r8 = 0xffff6600u;
                /* 8c02f8b8  bra 0x8c02f8be; 8c02f8ba  nop */
            }
            /* 8c02f8be  lds r13,fpul */
            fpul = r13;
            /* 8c02f8c0  mova @(0x8c02f984),r0 */
            /* 8c02f8c2  fmov.s @r0,fr2 */
            fr2 = rdf32(0x8c02f984u);
            /* 8c02f8c4  mova @(0x8c02f988),r0 */
            /* 8c02f8c6  mov.w @(0x8c02f950),r4 */
            /* 8c02f8c8  mov r13,r2 */
            /* 8c02f8ca  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            /* 8c02f8cc  fmov.s @r0,fr0 */
            fr0 = rdf32(0x8c02f988u);
            /* 8c02f8ce  mul.l r4,r13 */
            macl = r13 * 0xc8u;
            /* 8c02f8d0  mov.l @(0x8c02f98c),r1 */
            /* 8c02f8d2  mov #4,r0 */
            r0 = 0x4u;
            /* 8c02f8d4  mov.w @(0x8c02f952),r3 */
            /* 8c02f8d6  shll2 r2 */
            r2 = r13 << 2;
            /* 8c02f8d8  fmac fr0,fr3,fr2 */
            fr2 = sh4_fmac(fr0, fr3, fr2);
            /* 8c02f8da  sts macl,r4 */
            r4 = macl;
            /* 8c02f8dc  fmov.s fr2,@(r0,r15) */
            wrf32(r0 + r15, fr2);
            /* 8c02f8de  add r3,r4 */
            r4 += 0x8cu;
            /* 8c02f8e0  mov.l r2,@r15 */
            wr32(r15, r2);
            /* 8c02f8e2  mov.l @r1,r0 */
            /* 8c02f8e4  cmp/eq #2,r0 */
            /* 8c02f8e6  bf 0x8c02f91c */
            if (rd32(0x8c0a5b08u) != 0x2u) {
                /* 8c02f91c  mov.l @(0x8c02f9a8),r0 */
                /* 8c02f91e  mov #2,r2 */
                /* 8c02f920  cmp/ge r2,r13 */
                t = (s32)r13 >= (s32)0x2u;
                /* 8c02f922  mov.l @r0,r3 */
                /* 8c02f924  mov.l r3,@(8,r15) */
                wr32(r15 + 8u, rd32(0x8c0a5a64u));
                /* 8c02f926  bt 0x8c02f9b0 */
                if (t) {
                    /* 8c02f9b0  mov.w @(0x8c02fa88),r5 */
                    /* 8c02f9b2  mov r13,r4 */
                    /* 8c02f9b4  add #-2,r4 */
                    r4 = r13 - 2u;
                    /* 8c02f9b6  mov.l r10,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r10);
                    /* 8c02f9b8  mov r5,r3 */
                    /* 8c02f9ba  add #-50,r3 */
                    /* 8c02f9bc  mul.l r3,r4 */
                    macl = r4 * 0xc8u;
                    /* 8c02f9be  mov.l r4,@(16,r15) */
                    wr32(r15 + 16u, r4);
                    /* 8c02f9c0  mov #100,r7 */
                    /* 8c02f9c2  mov.w @(0x8c02fa8a),r1 */
                    r1 = 0x8cu;
                    /* 8c02f9c4  mov r7,r6 */
                    /* 8c02f9c6  mov.l @(0x8c02fa94),r2 */
                    /* 8c02f9c8  sts macl,r4 */
                    r4 = macl;
                    /* 8c02f9ca  jsr @r2; 8c02f9cc  add r1,r4 */
                    r4 += r1;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    arg_s0 = rd32(r15);
                    a.r[0] = r4;
                    a.r[1] = 0xfau;
                    a.r[2] = 0x64u;
                    a.r[3] = 0x64u;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.s[0] = arg_s0;
                    a.s[1] = 0;
                    r0 = tc_call(0x8c0299a4u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11);
                    /* 8c02f9ce  mov.l r9,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r9);
                    /* 8c02f9d0  mova @(0x8c02fa98),r0 */
                    /* 8c02f9d2  mov.l r11,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r11);
                    /* 8c02f9d4  mov #1,r6 */
                    r6 = 0x1u;
                    /* 8c02f9d6  mov.l @(24,r15),r3 */
                    r3 = rd32(r15 + 24u);
                    /* 8c02f9d8  mov #0,r5 */
                    r5 = 0x0u;
                    /* 8c02f9da  fmov.s @r0,fr7 */
                    fr7 = rdf32(0x8c02fa98u);
                    /* 8c02f9dc  mova @(0x8c02fa9c),r0 */
                    /* 8c02f9de  lds r3,fpul */
                    fpul = r3;
                    /* 8c02f9e0  mov r8,r7 */
                    r7 = r8;
                    /* 8c02f9e2  fmov.s @r0,fr6 */
                    fr6 = rdf32(0x8c02fa9cu);
                    /* 8c02f9e4  mova @(0x8c02faa0),r0 */
                    /* 8c02f9e6  fmov.s @r0,fr5 */
                    /* 8c02f9e8  mova @(0x8c02faa4),r0 */
                    /* 8c02f9ea  float fpul,fr3 */
                    /* 8c02f9ec  fmov.s @r0,fr0 */
                    /* 8c02f9ee  fmac fr0,fr3,fr5 */
                    fr5 = sh4_fmac(rdf32(0x8c02faa4u), ((f32)(s32)fpul), rdf32(0x8c02faa0u));
                } else {
                    /* 8c02f928  mov.l @(0x8c02f990),r3 */
                    /* 8c02f92a  mov #100,r7 */
                    r7 = 0x64u;
                    /* 8c02f92c  mov.l r10,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r10);
                    /* 8c02f92e  mov r7,r6 */
                    /* 8c02f930  jsr @r3; 8c02f932  mov r7,r5 */
                    r5 = r7;
                    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    arg_s0 = rd32(r15);
                    a.r[0] = r4;
                    a.r[1] = 0x64u;
                    a.r[2] = 0x64u;
                    a.r[3] = 0x64u;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.fr[2] = 0;
                    a.fr[3] = 0;
                    a.s[0] = arg_s0;
                    a.s[1] = 0;
                    r0 = tc_call(0x8c0299a4u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11);
                    /* 8c02f934  mova @(0x8c02f994),r0 */
                    /* 8c02f936  mov.l r9,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r9);
                    /* 8c02f938  mov r8,r7 */
                    r7 = r8;
                    /* 8c02f93a  mov.l r11,@-r15 */
                    r15 -= 4u;
                    wr32(r15, r11);
                    /* 8c02f93c  fmov.s @r0,fr7 */
                    fr7 = rdf32(0x8c02f994u);
                    /* 8c02f93e  mova @(0x8c02f9ac),r0 */
                    /* 8c02f940  fmov.s @r0,fr6 */
                    fr6 = rdf32(0x8c02f9acu);
                    /* 8c02f942  mov #16,r0 */
                    r0 = 0x10u;
                    /* 8c02f944  mov #0,r5 */
                    r5 = 0x0u;
                    /* 8c02f946  mov #1,r6 */
                    r6 = 0x1u;
                    /* 8c02f948  bra 0x8c02f9f0; 8c02f94a  fmov.s @(r0,r15),fr5 */
                    fr5 = rdf32(r0 + r15);
                }
                /* 8c02f9f0  mov.l @(0x8c02faa8),r0 */
                /* 8c02f9f2  mov.l @(12,r15),r3 */
                /* 8c02f9f4  mov.l @(0x8c02fab0),r2 */
                /* 8c02f9f6  mov.l @(r0,r3),r4 */
                r4 = rd32(rd32(r15 + 12u) + 0x8c0a6180u);
                /* 8c02f9f8  mova @(0x8c02faac),r0 */
                r0 = 0x8c02faacu;
                /* 8c02f9fa  jsr @r2; 8c02f9fc  fmov.s @r0,fr4 */
                fr4 = rdf32(r0);
                arg_s0 = rd32(r15);
                arg_s1 = rd32(r15 + 4u);
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = r7;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.s[0] = arg_s0;
                a.s[1] = arg_s1;
                r0 = tc_call(0x8c02872cu, &a);
                r12 = sh4_r(12);
                /* 8c02f9fe  add #12,r15 */
                r15 += 12u;
                /* 8c02fa00  mov.l @(0x8c02fab4),r2 */
                /* 8c02fa02  mov.l @(8,r15),r3 */
                /* 8c02fa04  mov.l r3,@r2 */
                wr32(0x8c0a5a64u, rd32(r15 + 8u));
            } else {
                /* 8c02f8e8  mov.w @(0x8c02f954),r5 */
                /* 8c02f8ea  mov #100,r7 */
                r7 = 0x64u;
                /* 8c02f8ec  mov.l @(0x8c02f990),r3 */
                /* 8c02f8ee  mov.l r10,@-r15 */
                r15 -= 4u;
                wr32(r15, r10);
                /* 8c02f8f0  jsr @r3; 8c02f8f2  mov r7,r6 */
                r6 = r7;
                sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                arg_s0 = rd32(r15);
                a.r[0] = r4;
                a.r[1] = 0xafu;
                a.r[2] = 0x64u;
                a.r[3] = 0x64u;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.s[0] = arg_s0;
                a.s[1] = 0;
                r0 = tc_call(0x8c0299a4u, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11);
                /* 8c02f8f4  mova @(0x8c02f994),r0 */
                /* 8c02f8f6  mov.l r9,@-r15 */
                r15 -= 4u;
                wr32(r15, r9);
                /* 8c02f8f8  mov.l r11,@-r15 */
                r15 -= 4u;
                wr32(r15, r11);
                /* 8c02f8fa  mov #1,r6 */
                /* 8c02f8fc  fmov.s @r0,fr7 */
                fr7 = rdf32(0x8c02f994u);
                /* 8c02f8fe  mova @(0x8c02f998),r0 */
                /* 8c02f900  fmov.s @r0,fr6 */
                fr6 = rdf32(0x8c02f998u);
                /* 8c02f902  mov #16,r0 */
                /* 8c02f904  fmov.s @(r0,r15),fr5 */
                fr5 = rdf32(r15 + 0x10u);
                /* 8c02f906  mov #0,r5 */
                /* 8c02f908  mov.l @(12,r15),r3 */
                /* 8c02f90a  mov r8,r7 */
                /* 8c02f90c  mov.l @(0x8c02f99c),r0 */
                /* 8c02f90e  mov.l @(0x8c02f9a4),r2 */
                /* 8c02f910  mov.l @(r0,r3),r4 */
                r4 = rd32(rd32(r15 + 12u) + 0x8c0a6180u);
                /* 8c02f912  mova @(0x8c02f9a0),r0 */
                r0 = 0x8c02f9a0u;
                /* 8c02f914  jsr @r2; 8c02f916  fmov.s @r0,fr4 */
                fr4 = rdf32(r0);
                arg_s0 = rd32(r15);
                arg_s1 = rd32(r15 + 4u);
                a.r[0] = r4;
                a.r[1] = 0x0u;
                a.r[2] = 0x1u;
                a.r[3] = r8;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.fr[3] = fr7;
                a.s[0] = arg_s0;
                a.s[1] = arg_s1;
                r0 = tc_call(0x8c02872cu, &a);
                r12 = sh4_r(12);
                /* 8c02f918  bra 0x8c02fa06; 8c02f91a  add #12,r15 */
                r15 += 12u;
            }
            /* 8c02fa06  mova @(0x8c02fab8),r0 */
            /* 8c02fa08  mov.w @(0x8c02fa8e),r5 */
            /* 8c02fa0a  mov.l @(0x8c02fabc),r3 */
            /* 8c02fa0c  mov r12,r4 */
            r4 = r12;
            /* 8c02fa0e  mov.w @(0x8c02fa8c),r6 */
            /* 8c02fa10  mov #0,r7 */
            /* 8c02fa12  fmov.s @r0,fr4 */
            fr4 = rdf32(0x8c02fab8u);
            /* 8c02fa14  jsr @r3; 8c02fa16  add #36,r4 */
            r4 += 36u;
            a.r[0] = r4;
            a.r[1] = 0x1388u;
            a.r[2] = 0x705fu;
            a.r[3] = 0x0u;
            a.fr[0] = fr4;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.fr[3] = 0;
            a.s[0] = 0;
            a.s[1] = 0;
            r0 = tc_call(0x8c061180u, &a);
            r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c02fa18  mov.l @(0x8c02fac0),r3 */
            /* 8c02fa1a  mov.l @r3,r2 */
            /* 8c02fa1c  cmp/eq r13,r2 */
            /* 8c02fa1e  bf 0x8c02fa4c */
            if (rd32(0x8c0a5a78u) != r13) {
                /* 8c02fa4c  mova @(0x8c02fab8),r0 */
                /* 8c02fa4e  mov.w @(0x8c02fa90),r6 */
                /* 8c02fa50  mov.l @(0x8c02fabc),r2 */
                /* 8c02fa52  mov #0,r7 */
                /* 8c02fa54  fmov.s @r0,fr4 */
                fr4 = rdf32(0x8c02fab8u);
                /* 8c02fa56  mov r12,r4 */
                r4 = r12;
                /* 8c02fa58  mov r7,r5 */
                /* 8c02fa5a  jsr @r2; 8c02fa5c  add #36,r4 */
                r4 += 36u;
                a.r[0] = r4;
                a.r[1] = 0x0u;
                a.r[2] = 0x7fffu;
                a.r[3] = 0x0u;
                a.fr[0] = fr4;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                r0 = tc_call(0x8c061180u, &a);
                r12 = sh4_r(12);
                /* 8c02fa5e  mov.l @(0x8c02fad0),r3 */
                /* 8c02fa60  mov #0,r5 */
                /* 8c02fa62  jsr @r3; 8c02fa64  mov r12,r4 */
                r4 = r12;
                a.r[0] = r12;
                a.r[1] = 0x0u;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                r0 = tc_call(0x8c028f6au, &a);
                r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            } else {
                /* 8c02fa20  mova @(0x8c02fab8),r0 */
                /* 8c02fa22  mov.w @(0x8c02fa8e),r5 */
                /* 8c02fa24  mov.l @(0x8c02fabc),r2 */
                /* 8c02fa26  mov r12,r4 */
                r4 = r12;
                /* 8c02fa28  mov.w @(0x8c02fa8c),r6 */
                /* 8c02fa2a  mov #0,r7 */
                /* 8c02fa2c  fmov.s @r0,fr4 */
                fr4 = rdf32(0x8c02fab8u);
                /* 8c02fa2e  jsr @r2; 8c02fa30  add #36,r4 */
                r4 += 36u;
                a.r[0] = r4;
                a.r[1] = 0x1388u;
                a.r[2] = 0x705fu;
                a.r[3] = 0x0u;
                a.fr[0] = fr4;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                r0 = tc_call(0x8c061180u, &a);
                r12 = sh4_r(12);
                /* 8c02fa32  mov.l @(0x8c02fac4),r3 */
                /* 8c02fa34  mov.l @(0x8c02fac8),r2 */
                /* 8c02fa36  mov.l @r3,r5 */
                r5 = rd32(0x8c0a76c4u);
                /* 8c02fa38  jsr @r2; 8c02fa3a  mov r12,r4 */
                r4 = r12;
                a.r[0] = r12;
                a.r[1] = r5;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                r0 = tc_call(0x8c05078cu, &a);
                r12 = sh4_r(12);
                /* 8c02fa3c  mov.l @(0x8c02facc),r3 */
                /* 8c02fa3e  mov.l @(0x8c02fad0),r2 */
                /* 8c02fa40  mov.l @r3,r5 */
                /* 8c02fa42  add #8,r5 */
                r5 = rd32(0x8c0d0e24u) + 8u;
                /* 8c02fa44  jsr @r2; 8c02fa46  mov r12,r4 */
                r4 = r12;
                a.r[0] = r12;
                a.r[1] = r5;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.fr[2] = 0;
                a.fr[3] = 0;
                a.s[0] = 0;
                a.s[1] = 0;
                r0 = tc_call(0x8c028f6au, &a);
                r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c02fa48  bra 0x8c02fa66; 8c02fa4a  nop */
            }
        } else {
            /* 8c02f8aa  bra 0x8c02fa66; 8c02f8ac  nop */
        }
        /* 8c02fa66  add #76,r12 */
        r12 += 76u;
        /* 8c02fa68  add #1,r13 */
        r13 += 1u;
    }
    /* 8c02fa76  add #16,r15 */
    r15 += 16u;
    /* 8c02fa78  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c02fa7a  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c02fa7c  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c02fa7e  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c02fa80  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c02fa82  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c02fa84  rts; 8c02fa86  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
