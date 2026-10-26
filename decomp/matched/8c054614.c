#include "tc_rt.h"

void fn_8c054614(void)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0;
    f32 fr0 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fr0; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c054614  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c054616  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c054618  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c05461a  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c05461c  mov.l @(0x8c054688),r3 */
    r3 = 0x8c0fc3d4u;
    /* 8c05461e  bra 0x8c054816; 8c054620  mov.l @r3,r11 */
    r11 = rd32(r3);
    while (r11 != 0) {
        /* 8c054816  tst r11,r11 */
        /* 8c054818  bt 0x8c05481e */
        /* 8c05481a  bra 0x8c054622; 8c05481c  nop */
        /* 8c054622  mov #116,r0 */
        /* 8c054624  mov.l @(r0,r11),r3 */
        /* 8c054626  mov #1,r4 */
        /* 8c054628  tst r4,r3 */
        /* 8c05462a  bf 0x8c054630 */
        do {
            if ((rd32(r11 + 0x74u) & 0x1u) != 0) {
                /* 8c054630  mov.w @(0x8c054676),r0 */
                /* 8c054632  mov.l @(r0,r11),r1 */
                /* 8c054634  tst r1,r1 */
                /* 8c054636  bf 0x8c05463c */
                if (rd32(r11 + 0xf0u) != 0) {
                    /* 8c05463c  mov.w @(0x8c054678),r0 */
                    /* 8c05463e  mov #4,r4 */
                    r4 = 0x4u;
                    /* 8c054640  mov.l @(0x8c05468c),r12 */
                    r12 = 0x8c0a76c4u;
                    /* 8c054642  mov.l @(r0,r11),r3 */
                    /* 8c054644  mov #116,r0 */
                    /* 8c054646  mov.l @r12,r13 */
                    /* 8c054648  sub r3,r13 */
                    r13 = rd32(0x8c0a76c4u) - rd32(r11 + 0xecu);
                    /* 8c05464a  mov.l @(r0,r11),r3 */
                    /* 8c05464c  tst r4,r3 */
                    /* 8c05464e  bf 0x8c054700 */
                    if ((rd32(r11 + 0x74u) & 0x4u) == 0) {
                        /* 8c054650  mov.w @(0x8c05467a),r0 */
                        r0 = 0xb8u;
                        /* 8c054652  mov.l @(r0,r11),r2 */
                        /* 8c054654  cmp/gt r2,r13 */
                        /* 8c054656  bt 0x8c054690 */
                        if ((s32)r13 <= (s32)rd32(r11 + 0xb8u)) {
                            /* 8c054658  mov.w @(0x8c05467c),r1 */
                            /* 8c05465a  add r11,r1 */
                            r1 = 0x88u + r11;
                            /* 8c05465c  mov.l @r1,r3 */
                            r3 = rd32(r1);
                            /* 8c05465e  mov.l @(4,r1),r2 */
                            r2 = rd32(r1 + 4u);
                            /* 8c054660  mov.l r3,@(52,r11) */
                            wr32(r11 + 52u, r3);
                            /* 8c054662  mov.l r2,@(56,r11) */
                            wr32(r11 + 56u, r2);
                            /* 8c054664  mov.l @(8,r1),r3 */
                            /* 8c054666  mov.l r3,@(60,r11) */
                            wr32(r11 + 60u, rd32(r1 + 8u));
                            /* 8c054668  bra 0x8c054812; 8c05466a  nop */
                            break;
                        }
                        /* 8c054690  mov.l @(r0,r11),r0 */
                        r0 = rd32(r0 + r11);
                        /* 8c054692  sub r0,r13 */
                        r13 -= r0;
                        /* 8c054694  mov.w @(0x8c0547b6),r0 */
                        r0 = 0xc4u;
                        /* 8c054696  mov.l @(r0,r11),r3 */
                        /* 8c054698  cmp/gt r3,r13 */
                        /* 8c05469a  bt 0x8c0546fc */
                        if ((s32)r13 <= (s32)rd32(r11 + 0xc4u)) {
                            /* 8c05469c  lds r13,fpul */
                            fpul = r13;
                            /* 8c05469e  mov.l @(r0,r11),r3 */
                            r3 = rd32(r0 + r11);
                            /* 8c0546a0  mov.w @(0x8c0547ba),r13 */
                            /* 8c0546a2  float fpul,fr3 */
                            fr3 = (f32)(s32)fpul;
                            /* 8c0546a4  lds r3,fpul */
                            fpul = r3;
                            /* 8c0546a6  mov.w @(0x8c0547b8),r12 */
                            /* 8c0546a8  add r11,r13 */
                            r13 = 0x88u + r11;
                            /* 8c0546aa  add r11,r12 */
                            r12 = 0xa4u + r11;
                            /* 8c0546ac  fmov fr3,fr5 */
                            fr5 = fr3;
                            /* 8c0546ae  float fpul,fr3 */
                            /* 8c0546b0  fmov fr3,fr4 */
                            fr4 = ((f32)(s32)fpul);
                            /* 8c0546b2  mov r11,r0 */
                            r0 = r11;
                            /* 8c0546b4  nop */
                            /* 8c0546b6  fldi0 fr3 */
                            /* 8c0546b8  fcmp/gt fr3,fr4 */
                            t = fr4 > (0.0f);
                            /* 8c0546ba  bf/s 0x8c0546ec; 8c0546bc  add #52,r0 */
                            r0 += 52u;
                            if (!t) {
                                /* 8c0546ec  mov.l @r13,r3 */
                                r3 = rd32(r13);
                                /* 8c0546ee  mov.l @(4,r13),r2 */
                                r2 = rd32(r13 + 4u);
                                /* 8c0546f0  mov.l r3,@r0 */
                                wr32(r0, r3);
                                /* 8c0546f2  mov.l r2,@(4,r0) */
                                wr32(r0 + 4u, r2);
                                /* 8c0546f4  mov.l @(8,r13),r3 */
                                /* 8c0546f6  mov.l r3,@(8,r0) */
                                wr32(r0 + 8u, rd32(r13 + 8u));
                                /* 8c0546f8  bra 0x8c054812; 8c0546fa  nop */
                                break;
                            }
                            /* 8c0546be  fmov fr5,fr10 */
                            /* 8c0546c0  fdiv fr4,fr10 */
                            fr10 = fr5 / fr4;
                            /* 8c0546c2  mov r12,r6 */
                            /* 8c0546c4  mov r13,r4 */
                            /* 8c0546c6  fmov.s @r4+,fr9 */
                            fr9 = rdf32(r13);
                            r4 = r13 + 4u;
                            /* 8c0546c8  mov r0,r5 */
                            /* 8c0546ca  fmov.s @r6+,fr7 */
                            fr7 = rdf32(r12);
                            r6 = r12 + 4u;
                            /* 8c0546cc  add #8,r5 */
                            r5 = r0 + 8u;
                            /* 8c0546ce  fmov.s @r4+,fr8 */
                            fr8 = rdf32(r4);
                            r4 += 4u;
                            /* 8c0546d0  fmov.s @r6+,fr6 */
                            fr6 = rdf32(r6);
                            r6 += 4u;
                            /* 8c0546d2  fsub fr9,fr7 */
                            fr7 = fr7 - fr9;
                            /* 8c0546d4  fmov.s @r4,fr5 */
                            fr5 = rdf32(r4);
                            /* 8c0546d6  fmov.s @r6,fr4 */
                            fr4 = rdf32(r6);
                            /* 8c0546d8  fsub fr8,fr6 */
                            fr6 = fr6 - fr8;
                            /* 8c0546da  fsub fr5,fr4 */
                            fr4 = fr4 - fr5;
                            /* 8c0546dc  fmov fr10,fr0 */
                            fr0 = fr10;
                            /* 8c0546de  fmac fr0,fr4,fr5 */
                            fr5 = sh4_fmac(fr0, fr4, fr5);
                            /* 8c0546e0  fmac fr0,fr6,fr8 */
                            fr8 = sh4_fmac(fr0, fr6, fr8);
                            /* 8c0546e2  fmac fr0,fr7,fr9 */
                            fr9 = sh4_fmac(fr0, fr7, fr9);
                            /* 8c0546e4  fmov.s fr5,@r5 */
                            wrf32(r5, fr5);
                            /* 8c0546e6  fmov.s fr8,@-r5 */
                            r5 -= 4u;
                            wrf32(r5, fr8);
                            /* 8c0546e8  bra 0x8c054812; 8c0546ea  fmov.s fr9,@r0 */
                            wrf32(r0, fr9);
                            break;
                        }
                        /* 8c0546fc  mov.l @(r0,r11),r1 */
                        r1 = rd32(r0 + r11);
                        /* 8c0546fe  sub r1,r13 */
                        r13 -= r1;
                    }
                    /* 8c054700  mov.w @(0x8c0547bc),r0 */
                    r0 = 0xd0u;
                    /* 8c054702  mov.l @(r0,r11),r3 */
                    /* 8c054704  cmp/gt r3,r13 */
                    /* 8c054706  bt 0x8c05471a */
                    if ((s32)r13 > (s32)rd32(r11 + 0xd0u)) {
                        /* 8c05471a  mov.l @(r0,r11),r0 */
                        r0 = rd32(r0 + r11);
                        /* 8c05471c  mov #2,r5 */
                        /* 8c05471e  sub r0,r13 */
                        r13 -= r0;
                        /* 8c054720  mov #116,r0 */
                        /* 8c054722  mov.l @(r0,r11),r3 */
                        /* 8c054724  tst r5,r3 */
                        /* 8c054726  bt 0x8c05474e */
                        if ((rd32(r11 + 0x74u) & 0x2u) == 0) {
                            /* 8c05474e  mov.w @(0x8c0547c2),r0 */
                            r0 = 0xdcu;
                            /* 8c054750  mov.l @(r0,r11),r2 */
                            /* 8c054752  cmp/gt r2,r13 */
                            /* 8c054754  bt 0x8c0547c6 */
                            if ((s32)r13 > (s32)rd32(r11 + 0xdcu)) {
                                /* 8c0547c6  mov.w @(0x8c054828),r3 */
                                /* 8c0547c8  mov.l @(r0,r11),r1 */
                                r1 = rd32(r0 + r11);
                                /* 8c0547ca  mov #116,r0 */
                                /* 8c0547cc  add r11,r3 */
                                r3 = 0xf4u + r11;
                                /* 8c0547ce  mov.l @r3,r2 */
                                r2 = rd32(r3);
                                /* 8c0547d0  sub r1,r13 */
                                r13 -= r1;
                                /* 8c0547d2  mov.l @(4,r3),r1 */
                                r1 = rd32(r3 + 4u);
                                /* 8c0547d4  mov.l r2,@(52,r11) */
                                wr32(r11 + 52u, r2);
                                /* 8c0547d6  mov.l r1,@(56,r11) */
                                wr32(r11 + 56u, r1);
                                /* 8c0547d8  mov.l @(8,r3),r2 */
                                /* 8c0547da  mov.l r2,@(60,r11) */
                                wr32(r11 + 60u, rd32(r3 + 8u));
                                /* 8c0547dc  mov.l @(r0,r11),r3 */
                                /* 8c0547de  tst r3,r4 */
                                /* 8c0547e0  bt 0x8c0547ee */
                                if ((r4 & rd32(r11 + 0x74u)) != 0) {
                                    /* 8c0547e2  mov.w @(0x8c05482a),r0 */
                                    r0 = 0xb8u;
                                    /* 8c0547e4  mov.l @(r0,r11),r1 */
                                    /* 8c0547e6  cmp/gt r1,r13 */
                                    /* 8c0547e8  bf 0x8c054812 */
                                    if ((s32)r13 <= (s32)rd32(r11 + 0xb8u)) break;
                                    /* 8c0547ea  mov.l @(r0,r11),r2 */
                                    r2 = rd32(r0 + r11);
                                    /* 8c0547ec  sub r2,r13 */
                                    r13 -= r2;
                                }
                                /* 8c0547ee  mov.w @(0x8c05482c),r0 */
                                /* 8c0547f0  mov.l @(r0,r11),r0 */
                                /* 8c0547f2  cmp/eq #-1,r0 */
                                /* 8c0547f4  bt 0x8c0547fe */
                                if (rd32(r11 + 0xf0u) != 0xffffffffu) {
                                    /* 8c0547f6  mov.w @(0x8c05482c),r0 */
                                    /* 8c0547f8  mov.l @(r0,r11),r2 */
                                    /* 8c0547fa  add #-1,r2 */
                                    /* 8c0547fc  mov.l r2,@(r0,r11) */
                                    wr32(r11 + 0xf0u, (rd32(r11 + 0xf0u) - 1u));
                                }
                                /* 8c0547fe  mov.w @(0x8c05482c),r0 */
                                /* 8c054800  mov.l @(r0,r11),r3 */
                                /* 8c054802  tst r3,r3 */
                                /* 8c054804  bt 0x8c054812 */
                                if (rd32(r11 + 0xf0u) != 0) {
                                    /* 8c054806  bsr 0x8c05438a; 8c054808  mov r11,r4 */
                                    r4 = r11;
                                    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                    a.r[0] = r11;
                                    r0 = tc_call(0x8c05438au, &a);
                                    r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                    /* 8c05480a  mov.l @r12,r2 */
                                    r2 = rd32(r12);
                                    /* 8c05480c  mov.w @(0x8c05482e),r0 */
                                    /* 8c05480e  add r2,r13 */
                                    r13 += r2;
                                    /* 8c054810  mov.l r13,@(r0,r11) */
                                    wr32(r11 + 0xecu, r13);
                                }
                            } else {
                                /* 8c054756  lds r13,fpul */
                                fpul = r13;
                                /* 8c054758  mov.l @(r0,r11),r3 */
                                r3 = rd32(r0 + r11);
                                /* 8c05475a  mov.w @(0x8c0547b8),r13 */
                                /* 8c05475c  float fpul,fr3 */
                                fr3 = (f32)(s32)fpul;
                                /* 8c05475e  lds r3,fpul */
                                fpul = r3;
                                /* 8c054760  mov.w @(0x8c0547c4),r12 */
                                /* 8c054762  add r11,r13 */
                                r13 = 0xa4u + r11;
                                /* 8c054764  add r11,r12 */
                                r12 = 0xf4u + r11;
                                /* 8c054766  fmov fr3,fr5 */
                                fr5 = fr3;
                                /* 8c054768  float fpul,fr3 */
                                /* 8c05476a  fmov fr3,fr4 */
                                fr4 = ((f32)(s32)fpul);
                                /* 8c05476c  mov r11,r0 */
                                r0 = r11;
                                /* 8c05476e  nop */
                                /* 8c054770  fldi0 fr3 */
                                /* 8c054772  fcmp/gt fr3,fr4 */
                                t = fr4 > (0.0f);
                                /* 8c054774  bf/s 0x8c0547a6; 8c054776  add #52,r0 */
                                r0 += 52u;
                                if (!t) {
                                    /* 8c0547a6  mov.l @r13,r3 */
                                    r3 = rd32(r13);
                                    /* 8c0547a8  mov.l @(4,r13),r2 */
                                    r2 = rd32(r13 + 4u);
                                    /* 8c0547aa  mov.l r3,@r0 */
                                    wr32(r0, r3);
                                    /* 8c0547ac  mov.l r2,@(4,r0) */
                                    wr32(r0 + 4u, r2);
                                    /* 8c0547ae  mov.l @(8,r13),r3 */
                                    /* 8c0547b0  mov.l r3,@(8,r0) */
                                    wr32(r0 + 8u, rd32(r13 + 8u));
                                    /* 8c0547b2  bra 0x8c054812; 8c0547b4  nop */
                                } else {
                                    /* 8c054778  fmov fr5,fr10 */
                                    /* 8c05477a  fdiv fr4,fr10 */
                                    fr10 = fr5 / fr4;
                                    /* 8c05477c  mov r12,r6 */
                                    /* 8c05477e  mov r13,r4 */
                                    /* 8c054780  fmov.s @r4+,fr8 */
                                    fr8 = rdf32(r13);
                                    r4 = r13 + 4u;
                                    /* 8c054782  mov r0,r5 */
                                    /* 8c054784  fmov.s @r6+,fr6 */
                                    fr6 = rdf32(r12);
                                    r6 = r12 + 4u;
                                    /* 8c054786  add #8,r5 */
                                    r5 = r0 + 8u;
                                    /* 8c054788  fmov.s @r4+,fr9 */
                                    fr9 = rdf32(r4);
                                    r4 += 4u;
                                    /* 8c05478a  fmov.s @r6+,fr7 */
                                    fr7 = rdf32(r6);
                                    r6 += 4u;
                                    /* 8c05478c  fsub fr8,fr6 */
                                    fr6 = fr6 - fr8;
                                    /* 8c05478e  fmov.s @r4,fr5 */
                                    fr5 = rdf32(r4);
                                    /* 8c054790  fmov.s @r6,fr4 */
                                    fr4 = rdf32(r6);
                                    /* 8c054792  fsub fr9,fr7 */
                                    fr7 = fr7 - fr9;
                                    /* 8c054794  fsub fr5,fr4 */
                                    fr4 = fr4 - fr5;
                                    /* 8c054796  fmov fr10,fr0 */
                                    fr0 = fr10;
                                    /* 8c054798  fmac fr0,fr4,fr5 */
                                    fr5 = sh4_fmac(fr0, fr4, fr5);
                                    /* 8c05479a  fmac fr0,fr7,fr9 */
                                    fr9 = sh4_fmac(fr0, fr7, fr9);
                                    /* 8c05479c  fmac fr0,fr6,fr8 */
                                    fr8 = sh4_fmac(fr0, fr6, fr8);
                                    /* 8c05479e  fmov.s fr5,@r5 */
                                    wrf32(r5, fr5);
                                    /* 8c0547a0  fmov.s fr9,@-r5 */
                                    r5 -= 4u;
                                    wrf32(r5, fr9);
                                    /* 8c0547a2  bra 0x8c054812; 8c0547a4  fmov.s fr8,@r0 */
                                    wrf32(r0, fr8);
                                }
                            }
                        } else {
                            /* 8c054728  mov.w @(0x8c0547be),r0 */
                            /* 8c05472a  mov.l @(r0,r11),r0 */
                            /* 8c05472c  cmp/eq #-1,r0 */
                            /* 8c05472e  bt 0x8c054738 */
                            if (rd32(r11 + 0xf0u) != 0xffffffffu) {
                                /* 8c054730  mov.w @(0x8c0547be),r0 */
                                /* 8c054732  mov.l @(r0,r11),r2 */
                                /* 8c054734  add #-1,r2 */
                                /* 8c054736  mov.l r2,@(r0,r11) */
                                wr32(r11 + 0xf0u, (rd32(r11 + 0xf0u) - 1u));
                            }
                            /* 8c054738  mov.w @(0x8c0547be),r0 */
                            /* 8c05473a  mov.l @(r0,r11),r3 */
                            /* 8c05473c  tst r3,r3 */
                            /* 8c05473e  bt 0x8c054812 */
                            if (rd32(r11 + 0xf0u) != 0) {
                                /* 8c054740  bsr 0x8c05438a; 8c054742  mov r11,r4 */
                                r4 = r11;
                                sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                a.r[0] = r11;
                                r0 = tc_call(0x8c05438au, &a);
                                r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                /* 8c054744  mov.l @r12,r2 */
                                r2 = rd32(r12);
                                /* 8c054746  mov.w @(0x8c0547c0),r0 */
                                r0 = 0xecu;
                                /* 8c054748  add r2,r13 */
                                r13 += r2;
                                /* 8c05474a  bra 0x8c054812; 8c05474c  mov.l r13,@(r0,r11) */
                                wr32(r0 + r11, r13);
                            }
                        }
                    } else {
                        /* 8c054708  mov.w @(0x8c0547b8),r1 */
                        /* 8c05470a  add r11,r1 */
                        r1 = 0xa4u + r11;
                        /* 8c05470c  mov.l @r1,r2 */
                        r2 = rd32(r1);
                        /* 8c05470e  mov.l @(4,r1),r3 */
                        r3 = rd32(r1 + 4u);
                        /* 8c054710  mov.l r2,@(52,r11) */
                        wr32(r11 + 52u, r2);
                        /* 8c054712  mov.l r3,@(56,r11) */
                        wr32(r11 + 56u, r3);
                        /* 8c054714  mov.l @(8,r1),r2 */
                        r2 = rd32(r1 + 8u);
                        /* 8c054716  bra 0x8c054812; 8c054718  mov.l r2,@(60,r11) */
                        wr32(r11 + 60u, r2);
                    }
                } else {
                    /* 8c054638  bra 0x8c054812; 8c05463a  nop */
                }
            } else {
                /* 8c05462c  bra 0x8c054812; 8c05462e  nop */
            }
        } while (0);
        /* 8c054812  mov #112,r0 */
        /* 8c054814  mov.l @(r0,r11),r11 */
        r11 = rd32(r11 + 0x70u);
    }
    /* 8c05481e  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c054820  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c054822  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c054824  rts; 8c054826  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
