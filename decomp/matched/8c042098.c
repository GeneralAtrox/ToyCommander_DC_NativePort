#include "tc_rt.h"

u32 fn_8c042098(s32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, s32 param_6, u32 param_7)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r8 = 0, r13 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    (void)param_5;
    (void)param_6;
    (void)param_7;
    r4 = (u32)param_1;
    r8 = sh4_r(8);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r8; (void)r13; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr2; (void)fr3;
    /* 8c042098  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c04209a  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c04209c  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c04209e  add #-16,r15 */
    r15 -= 16u;
    /* 8c0420a0  mov r4,r13 */
    r13 = r4;
    /* 8c0420a2  mov #100,r0 */
    /* 8c0420a4  mov.l r5,@(12,r15) */
    wr32(r15 + 12u, param_2);
    /* 8c0420a6  mov.l r6,@(8,r15) */
    wr32(r15 + 8u, param_3);
    /* 8c0420a8  mov.l r7,@(4,r15) */
    wr32(r15 + 4u, param_4);
    /* 8c0420aa  mov.l @(r0,r13),r0 */
    /* 8c0420ac  tst #0x02,r0 */
    /* 8c0420ae  bt 0x8c0420b4 */
    if ((rd32(r4 + 0x64u) & 0x02u) != 0) {
        /* 8c0420b0  bra 0x8c0421b0; 8c0420b2  mov #0,r0 */
        r0 = 0x0u;
    } else {
        /* 8c0420b4  mov.l @(0x8c042158),r3 */
        /* 8c0420b6  mov.l @r3,r2 */
        /* 8c0420b8  tst r2,r2 */
        /* 8c0420ba  bt 0x8c0420c6 */
        if (rd32(0x8c0a7304u) != 0) {
            /* 8c0420bc  mov.l @(36,r15),r2 */
            r2 = rd32(r15 + 36u);
            /* 8c0420be  fldi0 fr3 */
            fr3 = 0.0f;
            /* 8c0420c0  fmov.s fr3,@r2 */
            wrf32(r2, fr3);
            /* 8c0420c2  bra 0x8c0420cc; 8c0420c4  nop */
        } else {
            /* 8c0420c6  mov.l @(36,r15),r1 */
            r1 = rd32(r15 + 36u);
            /* 8c0420c8  fldi1 fr3 */
            fr3 = 1.0f;
            /* 8c0420ca  fmov.s fr3,@r1 */
            wrf32(r1, fr3);
        }
        /* 8c0420cc  mov.l @(28,r15),r8 */
        r8 = rd32(r15 + 28u);
        /* 8c0420ce  bsr 0x8c041cd8; 8c0420d0  mov r13,r4 */
        r4 = r13;
        sh4_set_r(8, r8); sh4_set_r(13, r13);
        a.r[0] = r13;
        a.rlo[0] = 0;
        a.rlo[1] = 0;
        r0 = tc_call(0x8c041cd8u, &a);
        r8 = sh4_r(8); r13 = sh4_r(13);
        /* 8c0420d2  mov.l r0,@r8 */
        wr32(r8, r0);
        /* 8c0420d4  mov.w @(0x8c04214e),r0 */
        /* 8c0420d6  mov.l @(12,r15),r3 */
        r3 = rd32(r15 + 12u);
        /* 8c0420d8  mov.l @(r0,r13),r4 */
        r4 = rd32(r13 + 0x108u);
        /* 8c0420da  mov.l @(36,r4),r2 */
        r2 = rd32(r4 + 36u);
        /* 8c0420dc  mov.l @(40,r4),r1 */
        r1 = rd32(r4 + 40u);
        /* 8c0420de  mov.l r2,@r3 */
        wr32(r3, r2);
        /* 8c0420e0  mov.l r1,@(4,r3) */
        wr32(r3 + 4u, r1);
        /* 8c0420e2  mov.l @(44,r4),r2 */
        /* 8c0420e4  mov.l r2,@(8,r3) */
        wr32(r3 + 8u, rd32(r4 + 44u));
        /* 8c0420e6  mov.w @(0x8c042150),r3 */
        /* 8c0420e8  mov.l @(8,r15),r0 */
        r0 = rd32(r15 + 8u);
        /* 8c0420ea  add r4,r3 */
        r3 = 0xa8u + r4;
        /* 8c0420ec  mov.l @r3,r2 */
        r2 = rd32(r3);
        /* 8c0420ee  mov.l @(4,r3),r1 */
        r1 = rd32(r3 + 4u);
        /* 8c0420f0  mov.l r2,@r0 */
        wr32(r0, r2);
        /* 8c0420f2  mov.l r1,@(4,r0) */
        wr32(r0 + 4u, r1);
        /* 8c0420f4  mov.l @(8,r3),r2 */
        /* 8c0420f6  mov.l r2,@(8,r0) */
        wr32(r0 + 8u, rd32(r3 + 8u));
        /* 8c0420f8  mov.l @(32,r15),r3 */
        /* 8c0420fa  tst r3,r3 */
        /* 8c0420fc  bt 0x8c0421ae */
        if (rd32(r15 + 32u) != 0) {
            /* 8c0420fe  mov.w @(0x8c042152),r0 */
            /* 8c042100  mov #9,r2 */
            /* 8c042102  mov.l @(r0,r13),r3 */
            /* 8c042104  mov.l @r3,r1 */
            r1 = rd32(rd32(r13 + 0x100u));
            /* 8c042106  cmp/gt r2,r1 */
            /* 8c042108  bf 0x8c0421a8 */
            if ((s32)r1 > (s32)0x9u) {
                /* 8c04210a  mov.w @(0x8c042154),r0 */
                /* 8c04210c  mov.l @(r0,r13),r4 */
                /* 8c04210e  add #112,r0 */
                /* 8c042110  fmov.s @(r0,r4),fr3 */
                fr3 = rdf32(rd32(r13 + 0x10cu) + 0x17cu);
                /* 8c042112  fmov.s fr3,@r15 */
                wrf32(r15, fr3);
                /* 8c042114  fmov.s @r15,fr2 */
                /* 8c042116  fldi0 fr3 */
                /* 8c042118  fcmp/gt fr2,fr3 */
                /* 8c04211a  bf 0x8c042126 */
                if ((0.0f) > rdf32(r15)) {
                    /* 8c04211c  mova @(0x8c04215c),r0 */
                    /* 8c04211e  fmov.s @r15,fr0 */
                    /* 8c042120  fmov.s @r0,fr1 */
                    /* 8c042122  fmul fr1,fr0 */
                    fr0 = rdf32(r15) * rdf32(0x8c04215cu);
                    /* 8c042124  fmov.s fr0,@r15 */
                    wrf32(r15, fr0);
                }
                /* 8c042126  mov #100,r0 */
                /* 8c042128  mov.l @(0x8c042160),r4 */
                /* 8c04212a  mov.l @(r0,r13),r3 */
                /* 8c04212c  and r4,r3 */
                r3 = rd32(r13 + 0x64u) & 0x00010001u;
                /* 8c04212e  cmp/eq r4,r3 */
                /* 8c042130  bf 0x8c04219e */
                if (r3 == 0x00010001u) {
                    /* 8c042132  mov.w @(0x8c042152),r0 */
                    /* 8c042134  mov.l @(r0,r13),r0 */
                    /* 8c042136  mov.l @r0,r0 */
                    r0 = rd32(rd32(r13 + 0x100u));
                    /* 8c042138  cmp/eq #12,r0 */
                    /* 8c04213a  bf 0x8c04216c */
                    if (r0 == 0xcu) {
                        /* 8c04213c  mov.l @(0x8c042164),r2 */
                        /* 8c04213e  jsr @r2; 8c042140  nop */
                        a.r[0] = 0;
                        a.rlo[0] = 0;
                        a.rlo[1] = 0;
                        r0 = tc_call(0x8c068220u, &a);
                        /* 8c042142  mov.l @(0x8c042168),r3 */
                        /* 8c042144  mov r0,r1 */
                        r1 = r0;
                        /* 8c042146  jsr @r3; 8c042148  mov #80,r0 */
                        r0 = 0x50u;
                        a.r[0] = 0;
                        a.rlo[0] = 0x50u;
                        a.rlo[1] = r1;
                        r0 = tc_call(0x8c067dc0u, &a);
                        r13 = sh4_r(13);
                        /* 8c04214a  bra 0x8c04217c; 8c04214c  add #-40,r0 */
                        r0 -= 40u;
                    } else {
                        /* 8c04216c  mov.l @(0x8c042288),r2 */
                        /* 8c04216e  jsr @r2; 8c042170  nop */
                        a.r[0] = 0;
                        a.rlo[0] = 0;
                        a.rlo[1] = 0;
                        r0 = tc_call(0x8c068220u, &a);
                        /* 8c042172  mov.l @(0x8c04228c),r3 */
                        /* 8c042174  mov r0,r1 */
                        r1 = r0;
                        /* 8c042176  jsr @r3; 8c042178  mov #50,r0 */
                        r0 = 0x32u;
                        a.r[0] = 0;
                        a.rlo[0] = 0x32u;
                        a.rlo[1] = r1;
                        r0 = tc_call(0x8c067dc0u, &a);
                        r13 = sh4_r(13);
                        /* 8c04217a  add #-25,r0 */
                        r0 -= 25u;
                    }
                    /* 8c04217c  lds r0,fpul */
                    /* 8c04217e  mova @(0x8c042290),r0 */
                    /* 8c042180  fmov.s @r15,fr2 */
                    /* 8c042182  fmov.s @r0,fr0 */
                    /* 8c042184  float fpul,fr3 */
                    /* 8c042186  fmac fr0,fr3,fr2 */
                    fr2 = sh4_fmac(rdf32(0x8c042290u), ((f32)(s32)r0), rdf32(r15));
                    /* 8c042188  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c04218a  fcmp/gt fr3,fr2 */
                    t = fr2 > fr3;
                    /* 8c04218c  bf/s 0x8c042194; 8c04218e  fmov.s fr2,@r15 */
                    wrf32(r15, fr2);
                    if (t) {
                        /* 8c042190  bra 0x8c04219e; 8c042192  fmov.s fr3,@r15 */
                        wrf32(r15, fr3);
                    } else {
                        /* 8c042194  fldi0 fr1 */
                        /* 8c042196  fcmp/gt fr2,fr1 */
                        /* 8c042198  bf 0x8c04219e */
                        if ((0.0f) > fr2) {
                            /* 8c04219a  fldi0 fr2 */
                            fr2 = 0.0f;
                            /* 8c04219c  fmov.s fr2,@r15 */
                            wrf32(r15, fr2);
                        }
                    }
                }
                /* 8c04219e  fmov.s @r15,fr3 */
                fr3 = rdf32(r15);
                /* 8c0421a0  mov.l @(4,r15),r3 */
                r3 = rd32(r15 + 4u);
                /* 8c0421a2  fmov.s fr3,@r3 */
                wrf32(r3, fr3);
                /* 8c0421a4  bra 0x8c0421ae; 8c0421a6  nop */
            } else {
                /* 8c0421a8  mov.l @(4,r15),r1 */
                r1 = rd32(r15 + 4u);
                /* 8c0421aa  fldi0 fr3 */
                fr3 = 0.0f;
                /* 8c0421ac  fmov.s fr3,@r1 */
                wrf32(r1, fr3);
            }
        }
        /* 8c0421ae  mov #1,r0 */
        r0 = 0x1u;
    }
    /* 8c0421b0  add #16,r15 */
    r15 += 16u;
    /* 8c0421b2  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0421b4  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c0421b6  rts; 8c0421b8  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(13, r13);
    return r0;
}
