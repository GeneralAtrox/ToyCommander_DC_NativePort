#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

s32 fn_8c0295f6(s32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_6, u32 param_7, u32 param_8, f32 param_fr4)
{
    u32 r0 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    (void)param_6;
    (void)param_7;
    (void)param_8;
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r0; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c0295f6  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c0295f8  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0295fa  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c0295fc  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c0295fe  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c029600  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c029602  add #-4,r15 */
    r15 -= 4u;
    /* 8c029604  mov.l @(36,r15),r9 */
    r9 = rd32(r15 + 36u);
    /* 8c029606  cmp/pz r4 */
    t = (s32)r4 >= 0;
    /* 8c029608  mov.l @(32,r15),r12 */
    r12 = rd32(r15 + 32u);
    /* 8c02960a  mov #1,r3 */
    r3 = 0x1u;
    /* 8c02960c  mov.l @(28,r15),r13 */
    r13 = rd32(r15 + 28u);
    /* 8c02960e  bt/s 0x8c029616; 8c029610  mov.l r3,@r9 */
    wr32(r9, r3);
    do {
        if (t) {
            /* 8c029616  mov #56,r3 */
            /* 8c029618  mov.l @(0x8c02967c),r2 */
            /* 8c02961a  mul.l r3,r4 */
            /* 8c02961c  sts macl,r4 */
            /* 8c02961e  add r2,r4 */
            r4 = ((r4 * 0x38u)) + 0x8c0c892cu;
            /* 8c029620  mov.l @(4,r4),r1 */
            /* 8c029622  tst r1,r1 */
            /* 8c029624  bf 0x8c02962a */
            if (rd32(r4 + 4u) != 0) {
                /* 8c02962a  mov.l @(0x8c029684),r1 */
                /* 8c02962c  mov.l @(0x8c029680),r3 */
                /* 8c02962e  mov.l @r1,r0 */
                r0 = rd32(0x8c0a5a6cu);
                /* 8c029630  mov.l @r3,r8 */
                r8 = rd32(0x8c0a76c4u);
                /* 8c029632  and #0x08,r0 */
                r0 &= 0x08u;
                /* 8c029634  mov.l @r4,r2 */
                r2 = rd32(r4);
                /* 8c029636  mov.l r0,@r15 */
                wr32(r15, r0);
                /* 8c029638  mov r8,r11 */
                /* 8c02963a  mov.l @(32,r4),r0 */
                r0 = rd32(r4 + 32u);
                /* 8c02963c  sub r2,r11 */
                r11 = r8 - r2;
                /* 8c02963e  cmp/eq #0,r0 */
                t = r0 == 0x0u;
                /* 8c029640  bt/s 0x8c029688; 8c029642  mov #0,r10 */
                r10 = 0x0u;
                if (t) {
                    /* 8c029688  lds r11,fpul */
                    fpul = r11;
                    /* 8c02968a  cmp/pz r11 */
                    t = (s32)r11 >= 0;
                    /* 8c02968c  bt/s 0x8c029698; 8c02968e  float fpul,fr3 */
                    fr3 = (f32)(s32)fpul;
                    if (!t) {
                        /* 8c029690  mov.l @(0x8c029934),r3 */
                        /* 8c029692  lds r3,fpul */
                        /* 8c029694  fsts fpul,fr2 */
                        /* 8c029696  fadd fr2,fr3 */
                        fr3 = fr3 + u2f(0x4f800000u);
                    }
                    /* 8c029698  mov.l @(4,r4),r2 */
                    r2 = rd32(r4 + 4u);
                    /* 8c02969a  lds r2,fpul */
                    fpul = r2;
                    /* 8c02969c  cmp/pz r2 */
                    t = (s32)r2 >= 0;
                    /* 8c02969e  bt/s 0x8c0296aa; 8c0296a0  float fpul,fr2 */
                    fr2 = (f32)(s32)fpul;
                    if (!t) {
                        /* 8c0296a2  mov.l @(0x8c029934),r1 */
                        /* 8c0296a4  lds r1,fpul */
                        /* 8c0296a6  fsts fpul,fr1 */
                        /* 8c0296a8  fadd fr1,fr2 */
                        fr2 = fr2 + u2f(0x4f800000u);
                    }
                    /* 8c0296aa  mov.l @r15,r3 */
                    r3 = rd32(r15);
                    /* 8c0296ac  fmov fr3,fr4 */
                    fr4 = fr3;
                    /* 8c0296ae  tst r3,r3 */
                    t = r3 == 0;
                    /* 8c0296b0  bf/s 0x8c029712; 8c0296b2  fdiv fr2,fr4 */
                    fr4 = fr4 / fr2;
                    if (!t) {
                        /* 8c029712  mov.l @(4,r4),r1 */
                        /* 8c029714  cmp/hi r1,r11 */
                        /* 8c029716  bf 0x8c029734 */
                        if (r11 <= rd32(r4 + 4u)) {
                            /* 8c029734  mov #12,r0 */
                            /* 8c029736  mov.l r10,@r9 */
                            wr32(r9, r10);
                            /* 8c029738  fmov.s @(r0,r4),fr3 */
                            /* 8c02973a  mov #16,r0 */
                            /* 8c02973c  fmov.s @r5,fr0 */
                            /* 8c02973e  fmov.s @r5,fr2 */
                            /* 8c029740  fsub fr0,fr3 */
                            /* 8c029742  fmov fr4,fr0 */
                            /* 8c029744  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr4, (rdf32(r4 + 0xcu) - rdf32(r5)), rdf32(r5));
                            /* 8c029746  fmov.s fr2,@r5 */
                            wrf32(r5, fr2);
                            /* 8c029748  fmov.s @(r0,r4),fr3 */
                            /* 8c02974a  mov #20,r0 */
                            /* 8c02974c  fmov.s @r6,fr0 */
                            /* 8c02974e  fmov.s @r6,fr2 */
                            /* 8c029750  fsub fr0,fr3 */
                            /* 8c029752  fmov fr4,fr0 */
                            /* 8c029754  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr4, (rdf32(r4 + 0x10u) - rdf32(r6)), rdf32(r6));
                            /* 8c029756  fmov.s fr2,@r6 */
                            wrf32(r6, fr2);
                            /* 8c029758  fmov.s @(r0,r4),fr3 */
                            /* 8c02975a  mov #24,r0 */
                            /* 8c02975c  fmov.s @r7,fr0 */
                            /* 8c02975e  fmov.s @r7,fr2 */
                            /* 8c029760  fsub fr0,fr3 */
                            /* 8c029762  fmov fr4,fr0 */
                            /* 8c029764  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr4, (rdf32(r4 + 0x14u) - rdf32(param_r7)), rdf32(param_r7));
                            /* 8c029766  fmov.s fr2,@r7 */
                            wrf32(param_r7, fr2);
                            /* 8c029768  fmov.s @(r0,r4),fr3 */
                            /* 8c02976a  fmov.s @r13,fr0 */
                            /* 8c02976c  fmov.s @r13,fr2 */
                            /* 8c02976e  fsub fr0,fr3 */
                            /* 8c029770  fmov fr4,fr0 */
                            /* 8c029772  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr4, (rdf32(r4 + 0x18u) - rdf32(r13)), rdf32(r13));
                            /* 8c029774  fmov.s fr2,@r13 */
                            wrf32(r13, fr2);
                            /* 8c029776  mov.l @(28,r4),r2 */
                            r2 = rd32(r4 + 28u);
                            /* 8c029778  mov.l @r12,r3 */
                            r3 = rd32(r12);
                            /* 8c02977a  sub r3,r2 */
                            r2 -= r3;
                            /* 8c02977c  lds r2,fpul */
                            fpul = r2;
                            /* 8c02977e  mov.l @r12,r2 */
                            r2 = rd32(r12);
                            /* 8c029780  float fpul,fr3 */
                            /* 8c029782  fmul fr4,fr3 */
                            /* 8c029784  ftrc fr3,fpul */
                            fpul = (u32)sh4_ftrc((((f32)(s32)fpul) * fr4));
                            /* 8c029786  sts fpul,r3 */
                            r3 = fpul;
                            /* 8c029788  add r3,r2 */
                            r2 += r3;
                            /* 8c02978a  bra 0x8c029922; 8c02978c  mov.l r2,@r12 */
                            wr32(r12, r2);
                        } else {
                            /* 8c029718  mov #12,r0 */
                            /* 8c02971a  fmov.s @(r0,r4),fr3 */
                            fr3 = rdf32(r4 + 0xcu);
                            /* 8c02971c  mov #16,r0 */
                            /* 8c02971e  fmov.s fr3,@r5 */
                            wrf32(r5, fr3);
                            /* 8c029720  fmov.s @(r0,r4),fr3 */
                            fr3 = rdf32(r4 + 0x10u);
                            /* 8c029722  mov #20,r0 */
                            /* 8c029724  fmov.s fr3,@r6 */
                            wrf32(r6, fr3);
                            /* 8c029726  fmov.s @(r0,r4),fr3 */
                            fr3 = rdf32(r4 + 0x14u);
                            /* 8c029728  mov #24,r0 */
                            /* 8c02972a  fmov.s fr3,@r7 */
                            wrf32(param_r7, fr3);
                            /* 8c02972c  fmov.s @(r0,r4),fr3 */
                            fr3 = rdf32(r4 + 0x18u);
                            /* 8c02972e  fmov.s fr3,@r13 */
                            wrf32(r13, fr3);
                            /* 8c029730  bra 0x8c02983a; 8c029732  mov.l @(28,r4),r3 */
                            r3 = rd32(r4 + 28u);
                            /* 8c02983a  bra 0x8c029922; 8c02983c  mov.l r3,@r12 */
                            wr32(r12, r3);
                        }
                    } else {
                        /* 8c0296b4  mov.l @(4,r4),r3 */
                        /* 8c0296b6  cmp/hs r3,r11 */
                        /* 8c0296b8  bf 0x8c0296be */
                        if (r11 < rd32(r4 + 4u)) {
                            /* 8c0296be  mov #12,r0 */
                            /* 8c0296c0  fmov fr4,fr0 */
                            fr0 = fr4;
                            /* 8c0296c2  mov.l r10,@r9 */
                            wr32(r9, r10);
                            /* 8c0296c4  fmov.s @r5,fr3 */
                            fr3 = rdf32(r5);
                            /* 8c0296c6  fmov.s @(r0,r4),fr5 */
                            fr5 = rdf32(r4 + 0xcu);
                            /* 8c0296c8  mov #16,r0 */
                            /* 8c0296ca  fsub fr5,fr3 */
                            /* 8c0296cc  fmov fr5,fr2 */
                            /* 8c0296ce  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr0, (fr3 - fr5), fr5);
                            /* 8c0296d0  fmov.s fr2,@r5 */
                            wrf32(r5, fr2);
                            /* 8c0296d2  fmov.s @(r0,r4),fr5 */
                            fr5 = rdf32(r4 + 0x10u);
                            /* 8c0296d4  mov #20,r0 */
                            /* 8c0296d6  fmov.s @r6,fr3 */
                            /* 8c0296d8  fmov fr5,fr2 */
                            /* 8c0296da  fsub fr5,fr3 */
                            /* 8c0296dc  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr0, (rdf32(r6) - fr5), fr5);
                            /* 8c0296de  fmov.s fr2,@r6 */
                            wrf32(r6, fr2);
                            /* 8c0296e0  fmov.s @(r0,r4),fr5 */
                            fr5 = rdf32(r4 + 0x14u);
                            /* 8c0296e2  mov #24,r0 */
                            /* 8c0296e4  fmov.s @r7,fr3 */
                            /* 8c0296e6  fmov fr5,fr2 */
                            /* 8c0296e8  fsub fr5,fr3 */
                            /* 8c0296ea  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr0, (rdf32(param_r7) - fr5), fr5);
                            /* 8c0296ec  fmov.s fr2,@r7 */
                            wrf32(param_r7, fr2);
                            /* 8c0296ee  fmov.s @r13,fr3 */
                            fr3 = rdf32(r13);
                            /* 8c0296f0  fmov.s @(r0,r4),fr5 */
                            fr5 = rdf32(r4 + 0x18u);
                            /* 8c0296f2  fsub fr5,fr3 */
                            /* 8c0296f4  fmov fr5,fr2 */
                            /* 8c0296f6  fmac fr0,fr3,fr2 */
                            fr2 = sh4_fmac(fr0, (fr3 - fr5), fr5);
                            /* 8c0296f8  fmov.s fr2,@r13 */
                            wrf32(r13, fr2);
                            /* 8c0296fa  mov.l @(28,r4),r5 */
                            r5 = rd32(r4 + 28u);
                            /* 8c0296fc  lds r5,fpul */
                            fpul = r5;
                            /* 8c0296fe  mov.l @r12,r3 */
                            r3 = rd32(r12);
                            /* 8c029700  float fpul,fr3 */
                            fr3 = (f32)(s32)fpul;
                            /* 8c029702  sub r5,r3 */
                            r3 -= r5;
                            /* 8c029704  lds r3,fpul */
                            /* 8c029706  float fpul,fr2 */
                            /* 8c029708  fmac fr0,fr2,fr3 */
                            fr3 = sh4_fmac(fr0, ((f32)(s32)r3), fr3);
                            /* 8c02970a  ftrc fr3,fpul */
                            fpul = (u32)sh4_ftrc(fr3);
                            /* 8c02970c  sts fpul,r3 */
                            r3 = fpul;
                            /* 8c02970e  bra 0x8c029922; 8c029710  mov.l r3,@r12 */
                            wr32(r12, r3);
                        } else {
                            /* 8c0296ba  bra 0x8c029922; 8c0296bc  nop */
                        }
                    }
                } else {
                    /* 8c029644  cmp/eq #1,r0 */
                    /* 8c029646  bf 0x8c02964c */
                    if (r0 == 0x1u) {
                        /* 8c029648  bra 0x8c02978e; 8c02964a  nop */
                        /* 8c02978e  mov.l @(4,r4),r1 */
                        /* 8c029790  cmp/hi r1,r11 */
                        /* 8c029792  bf 0x8c02979e */
                        if (r11 > rd32(r4 + 4u)) {
                            /* 8c029794  mov.l r8,@r4 */
                            wr32(r4, r8);
                            /* 8c029796  mov.l @(8,r4),r0 */
                            /* 8c029798  tst r0,r0 */
                            /* 8c02979a  movt r0 */
                            /* 8c02979c  mov.l r0,@(8,r4) */
                            wr32(r4 + 8u, (rd32(r4 + 8u) == 0));
                        }
                        /* 8c02979e  bra 0x8c029924; 8c0297a0  mov.l @(8,r4),r0 */
                        r0 = rd32(r4 + 8u);
                        break;
                    }
                    /* 8c02964c  cmp/eq #2,r0 */
                    /* 8c02964e  bf 0x8c029654 */
                    if (r0 != 0x2u) {
                        /* 8c029654  cmp/eq #3,r0 */
                        /* 8c029656  bf 0x8c02965c */
                        if (r0 != 0x3u) {
                            /* 8c02965c  bra 0x8c029922; 8c02965e  nop */
                        } else {
                            /* 8c029658  bra 0x8c029896; 8c02965a  nop */
                            /* 8c029896  mov.l @(4,r4),r1 */
                            /* 8c029898  tst r1,r1 */
                            /* 8c02989a  bt 0x8c029922 */
                            /* 8c02989c  mov.l @r15,r1 */
                            /* 8c02989e  tst r1,r1 */
                            /* 8c0298a0  bf 0x8c029922 */
                            if (rd32(r4 + 4u) != 0 && rd32(r15) == 0) {
                                /* 8c0298a2  mov.l @(4,r4),r1 */
                                /* 8c0298a4  cmp/hi r1,r11 */
                                /* 8c0298a6  bf 0x8c0298b4 */
                                if (r11 > rd32(r4 + 4u)) {
                                    /* 8c0298a8  mov r10,r11 */
                                    r11 = r10;
                                    /* 8c0298aa  mov.l r8,@r4 */
                                    wr32(r4, r8);
                                    /* 8c0298ac  mov.l @(8,r4),r0 */
                                    /* 8c0298ae  tst r0,r0 */
                                    /* 8c0298b0  movt r0 */
                                    /* 8c0298b2  mov.l r0,@(8,r4) */
                                    wr32(r4 + 8u, (rd32(r4 + 8u) == 0));
                                }
                                /* 8c0298b4  lds r11,fpul */
                                fpul = r11;
                                /* 8c0298b6  cmp/pz r11 */
                                t = (s32)r11 >= 0;
                                /* 8c0298b8  mov.l r10,@r9 */
                                wr32(r9, r10);
                                /* 8c0298ba  bt/s 0x8c0298c6; 8c0298bc  float fpul,fr3 */
                                fr3 = (f32)(s32)fpul;
                                if (!t) {
                                    /* 8c0298be  mov.l @(0x8c029934),r3 */
                                    /* 8c0298c0  lds r3,fpul */
                                    /* 8c0298c2  fsts fpul,fr2 */
                                    /* 8c0298c4  fadd fr2,fr3 */
                                    fr3 = fr3 + u2f(0x4f800000u);
                                }
                                /* 8c0298c6  mov.l @(4,r4),r2 */
                                r2 = rd32(r4 + 4u);
                                /* 8c0298c8  lds r2,fpul */
                                fpul = r2;
                                /* 8c0298ca  cmp/pz r2 */
                                t = (s32)r2 >= 0;
                                /* 8c0298cc  bt/s 0x8c0298d8; 8c0298ce  float fpul,fr2 */
                                fr2 = (f32)(s32)fpul;
                                if (!t) {
                                    /* 8c0298d0  mov.l @(0x8c029934),r1 */
                                    /* 8c0298d2  lds r1,fpul */
                                    /* 8c0298d4  fsts fpul,fr1 */
                                    /* 8c0298d6  fadd fr1,fr2 */
                                    fr2 = fr2 + u2f(0x4f800000u);
                                }
                                /* 8c0298d8  fmov fr3,fr6 */
                                /* 8c0298da  fdiv fr2,fr6 */
                                fr6 = fr3 / fr2;
                                /* 8c0298dc  fmov.s @r13,fr3 */
                                fr3 = rdf32(r13);
                                /* 8c0298de  mov.l @(0x8c029938),r6 */
                                r6 = 0x8c0fc430u;
                                /* 8c0298e0  fmul fr3,fr4 */
                                fr4 = fr4 * fr3;
                                /* 8c0298e2  mov.l @(28,r4),r3 */
                                r3 = rd32(r4 + 28u);
                                /* 8c0298e4  fmov.s @r6,fr2 */
                                fr2 = rdf32(0x8c0fc430u);
                                /* 8c0298e6  tst r3,r3 */
                                t = r3 == 0;
                                /* 8c0298e8  fadd fr4,fr2 */
                                /* 8c0298ea  fmov fr2,fr5 */
                                fr5 = (fr2 + fr4);
                                /* 8c0298ec  bt/s 0x8c02990a; 8c0298ee  fmul fr6,fr5 */
                                fr5 = fr5 * fr6;
                                if (t) {
                                    /* 8c02990a  fmov.s @r5,fr3 */
                                    fr3 = rdf32(r5);
                                    /* 8c02990c  fmov fr4,fr2 */
                                    fr2 = fr4;
                                    /* 8c02990e  fsub fr5,fr3 */
                                    fr3 = fr3 - fr5;
                                    /* 8c029910  fneg fr2 */
                                    /* 8c029912  fcmp/gt fr3,fr2 */
                                    t = (-fr2) > fr3;
                                    /* 8c029914  bf/s 0x8c029922; 8c029916  fmov.s fr3,@r5 */
                                    wrf32(r5, fr3);
                                    if (t) {
                                        /* 8c029918  fmov.s @r6,fr3 */
                                        /* 8c02991a  fmov.s @r5,fr2 */
                                        /* 8c02991c  fadd fr4,fr3 */
                                        /* 8c02991e  fadd fr3,fr2 */
                                        fr2 = rdf32(r5) + (rdf32(r6) + fr4);
                                        /* 8c029920  fmov.s fr2,@r5 */
                                        wrf32(r5, fr2);
                                    }
                                } else {
                                    /* 8c0298f0  fmov.s @r5,fr3 */
                                    /* 8c0298f2  fadd fr5,fr3 */
                                    fr3 = rdf32(r5) + fr5;
                                    /* 8c0298f4  fmov.s fr3,@r5 */
                                    wrf32(r5, fr3);
                                    /* 8c0298f6  fmov.s @r6,fr2 */
                                    /* 8c0298f8  fadd fr4,fr2 */
                                    fr2 = rdf32(r6) + fr4;
                                    /* 8c0298fa  fcmp/gt fr2,fr3 */
                                    /* 8c0298fc  bf 0x8c029922 */
                                    if (fr3 > fr2) {
                                        /* 8c0298fe  fmov.s @r6,fr3 */
                                        /* 8c029900  fmov.s @r5,fr2 */
                                        /* 8c029902  fadd fr4,fr3 */
                                        /* 8c029904  fsub fr3,fr2 */
                                        fr2 = rdf32(r5) - (rdf32(r6) + fr4);
                                        /* 8c029906  bra 0x8c029922; 8c029908  fmov.s fr2,@r5 */
                                        wrf32(r5, fr2);
                                    }
                                }
                            }
                        }
                    } else {
                        /* 8c029650  bra 0x8c0297a2; 8c029652  nop */
                        /* 8c0297a2  mov.l @(4,r4),r3 */
                        /* 8c0297a4  tst r3,r3 */
                        /* 8c0297a6  bf 0x8c0297ac */
                        if (rd32(r4 + 4u) != 0) {
                            /* 8c0297ac  mov.l @(4,r4),r2 */
                            /* 8c0297ae  cmp/hi r2,r11 */
                            /* 8c0297b0  bf 0x8c0297be */
                            if (r11 > rd32(r4 + 4u)) {
                                /* 8c0297b2  mov r10,r11 */
                                r11 = r10;
                                /* 8c0297b4  mov.l r8,@r4 */
                                wr32(r4, r8);
                                /* 8c0297b6  mov.l @(8,r4),r0 */
                                /* 8c0297b8  tst r0,r0 */
                                /* 8c0297ba  movt r0 */
                                /* 8c0297bc  mov.l r0,@(8,r4) */
                                wr32(r4 + 8u, (rd32(r4 + 8u) == 0));
                            }
                            /* 8c0297be  lds r11,fpul */
                            fpul = r11;
                            /* 8c0297c0  cmp/pz r11 */
                            t = (s32)r11 >= 0;
                            /* 8c0297c2  bt/s 0x8c0297ce; 8c0297c4  float fpul,fr3 */
                            fr3 = (f32)(s32)fpul;
                            if (!t) {
                                /* 8c0297c6  mov.l @(0x8c029934),r3 */
                                /* 8c0297c8  lds r3,fpul */
                                /* 8c0297ca  fsts fpul,fr2 */
                                /* 8c0297cc  fadd fr2,fr3 */
                                fr3 = fr3 + u2f(0x4f800000u);
                            }
                            /* 8c0297ce  mov.l @(4,r4),r2 */
                            r2 = rd32(r4 + 4u);
                            /* 8c0297d0  lds r2,fpul */
                            fpul = r2;
                            /* 8c0297d2  cmp/pz r2 */
                            t = (s32)r2 >= 0;
                            /* 8c0297d4  bt/s 0x8c0297e0; 8c0297d6  float fpul,fr2 */
                            fr2 = (f32)(s32)fpul;
                            if (!t) {
                                /* 8c0297d8  mov.l @(0x8c029934),r1 */
                                /* 8c0297da  lds r1,fpul */
                                /* 8c0297dc  fsts fpul,fr1 */
                                /* 8c0297de  fadd fr1,fr2 */
                                fr2 = fr2 + u2f(0x4f800000u);
                            }
                            /* 8c0297e0  fmov fr3,fr4 */
                            fr4 = fr3;
                            /* 8c0297e2  mov.l r10,@r9 */
                            wr32(r9, r10);
                            /* 8c0297e4  mov.l @(8,r4),r3 */
                            /* 8c0297e6  tst r3,r3 */
                            t = rd32(r4 + 8u) == 0;
                            /* 8c0297e8  bt/s 0x8c02983e; 8c0297ea  fdiv fr2,fr4 */
                            fr4 = fr4 / fr2;
                            if (t) {
                                /* 8c02983e  mov #12,r0 */
                                /* 8c029840  fmov.s @r5,fr0 */
                                /* 8c029842  fmov.s @(r0,r4),fr3 */
                                /* 8c029844  mov #16,r0 */
                                /* 8c029846  fmov.s @r5,fr2 */
                                /* 8c029848  fsub fr0,fr3 */
                                /* 8c02984a  fmov fr4,fr0 */
                                /* 8c02984c  fmac fr0,fr3,fr2 */
                                fr2 = sh4_fmac(fr4, (rdf32(r4 + 0xcu) - rdf32(r5)), rdf32(r5));
                                /* 8c02984e  fmov.s fr2,@r5 */
                                wrf32(r5, fr2);
                                /* 8c029850  fmov.s @(r0,r4),fr3 */
                                /* 8c029852  mov #20,r0 */
                                /* 8c029854  fmov.s @r6,fr0 */
                                /* 8c029856  fmov.s @r6,fr2 */
                                /* 8c029858  fsub fr0,fr3 */
                                /* 8c02985a  fmov fr4,fr0 */
                                /* 8c02985c  fmac fr0,fr3,fr2 */
                                fr2 = sh4_fmac(fr4, (rdf32(r4 + 0x10u) - rdf32(r6)), rdf32(r6));
                                /* 8c02985e  fmov.s fr2,@r6 */
                                wrf32(r6, fr2);
                                /* 8c029860  fmov.s @r7,fr0 */
                                /* 8c029862  fmov.s @(r0,r4),fr3 */
                                /* 8c029864  mov #24,r0 */
                                /* 8c029866  fmov.s @r7,fr2 */
                                /* 8c029868  fsub fr0,fr3 */
                                /* 8c02986a  fmov fr4,fr0 */
                                /* 8c02986c  fmac fr0,fr3,fr2 */
                                fr2 = sh4_fmac(fr4, (rdf32(r4 + 0x14u) - rdf32(param_r7)), rdf32(param_r7));
                                /* 8c02986e  fmov.s fr2,@r7 */
                                wrf32(param_r7, fr2);
                                /* 8c029870  fmov.s @(r0,r4),fr3 */
                                /* 8c029872  fmov.s @r13,fr0 */
                                /* 8c029874  fmov.s @r13,fr2 */
                                /* 8c029876  fsub fr0,fr3 */
                                /* 8c029878  fmov fr4,fr0 */
                                /* 8c02987a  fmac fr0,fr3,fr2 */
                                fr2 = sh4_fmac(fr4, (rdf32(r4 + 0x18u) - rdf32(r13)), rdf32(r13));
                                /* 8c02987c  fmov.s fr2,@r13 */
                                wrf32(r13, fr2);
                                /* 8c02987e  mov.l @(28,r4),r2 */
                                r2 = rd32(r4 + 28u);
                                /* 8c029880  mov.l @r12,r3 */
                                r3 = rd32(r12);
                                /* 8c029882  sub r3,r2 */
                                r2 -= r3;
                                /* 8c029884  lds r2,fpul */
                                fpul = r2;
                                /* 8c029886  mov.l @r12,r2 */
                                r2 = rd32(r12);
                                /* 8c029888  float fpul,fr3 */
                                /* 8c02988a  fmul fr4,fr3 */
                                /* 8c02988c  ftrc fr3,fpul */
                                fpul = (u32)sh4_ftrc((((f32)(s32)fpul) * fr4));
                                /* 8c02988e  sts fpul,r3 */
                                r3 = fpul;
                                /* 8c029890  add r3,r2 */
                                r2 += r3;
                                /* 8c029892  bra 0x8c029922; 8c029894  mov.l r2,@r12 */
                                wr32(r12, r2);
                            } else {
                                /* 8c0297ec  mov #12,r0 */
                                /* 8c0297ee  fmov.s @r5,fr3 */
                                fr3 = rdf32(r5);
                                /* 8c0297f0  fmov.s @(r0,r4),fr5 */
                                fr5 = rdf32(r4 + 0xcu);
                                /* 8c0297f2  mov #16,r0 */
                                /* 8c0297f4  fmov fr4,fr0 */
                                fr0 = fr4;
                                /* 8c0297f6  fsub fr5,fr3 */
                                /* 8c0297f8  fmov fr5,fr2 */
                                /* 8c0297fa  fmac fr0,fr3,fr2 */
                                fr2 = sh4_fmac(fr0, (fr3 - fr5), fr5);
                                /* 8c0297fc  fmov.s fr2,@r5 */
                                wrf32(r5, fr2);
                                /* 8c0297fe  fmov.s @r6,fr3 */
                                fr3 = rdf32(r6);
                                /* 8c029800  fmov.s @(r0,r4),fr5 */
                                fr5 = rdf32(r4 + 0x10u);
                                /* 8c029802  mov #20,r0 */
                                /* 8c029804  fsub fr5,fr3 */
                                /* 8c029806  fmov fr5,fr2 */
                                /* 8c029808  fmac fr0,fr3,fr2 */
                                fr2 = sh4_fmac(fr0, (fr3 - fr5), fr5);
                                /* 8c02980a  fmov.s fr2,@r6 */
                                wrf32(r6, fr2);
                                /* 8c02980c  fmov.s @r7,fr3 */
                                fr3 = rdf32(param_r7);
                                /* 8c02980e  fmov.s @(r0,r4),fr5 */
                                fr5 = rdf32(r4 + 0x14u);
                                /* 8c029810  mov #24,r0 */
                                /* 8c029812  fsub fr5,fr3 */
                                /* 8c029814  fmov fr5,fr2 */
                                /* 8c029816  fmac fr0,fr3,fr2 */
                                fr2 = sh4_fmac(fr0, (fr3 - fr5), fr5);
                                /* 8c029818  fmov.s fr2,@r7 */
                                wrf32(param_r7, fr2);
                                /* 8c02981a  fmov.s @r13,fr3 */
                                fr3 = rdf32(r13);
                                /* 8c02981c  fmov.s @(r0,r4),fr5 */
                                fr5 = rdf32(r4 + 0x18u);
                                /* 8c02981e  fsub fr5,fr3 */
                                /* 8c029820  fmov fr5,fr2 */
                                /* 8c029822  fmac fr0,fr3,fr2 */
                                fr2 = sh4_fmac(fr0, (fr3 - fr5), fr5);
                                /* 8c029824  fmov.s fr2,@r13 */
                                wrf32(r13, fr2);
                                /* 8c029826  mov.l @(28,r4),r5 */
                                r5 = rd32(r4 + 28u);
                                /* 8c029828  lds r5,fpul */
                                /* 8c02982a  float fpul,fr3 */
                                /* 8c02982c  mov.l @r12,r3 */
                                /* 8c02982e  sub r5,r3 */
                                /* 8c029830  lds r3,fpul */
                                /* 8c029832  float fpul,fr2 */
                                /* 8c029834  fmac fr0,fr2,fr3 */
                                fr3 = sh4_fmac(fr0, ((f32)(s32)(rd32(r12) - r5)), ((f32)(s32)r5));
                                /* 8c029836  ftrc fr3,fpul */
                                fpul = (u32)sh4_ftrc(fr3);
                                /* 8c029838  sts fpul,r3 */
                                r3 = fpul;
                                /* 8c02983a  bra 0x8c029922; 8c02983c  mov.l r3,@r12 */
                                wr32(r12, r3);
                            }
                        } else {
                            /* 8c0297a8  bra 0x8c029922; 8c0297aa  nop */
                        }
                    }
                }
            } else {
                /* 8c029626  bra 0x8c029922; 8c029628  nop */
            }
        } else {
            /* 8c029612  bra 0x8c029922; 8c029614  nop */
        }
        /* 8c029922  mov #1,r0 */
        r0 = 0x1u;
    } while (0);
    /* 8c029924  add #4,r15 */
    r15 += 4u;
    /* 8c029926  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c029928  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c02992a  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c02992c  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c02992e  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c029930  rts; 8c029932  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
