#include "tc_rt.h"

s32 fn_8c059794(s32 param_1, s32 param_2)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, fl_ = 0;
    f32 fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_1;
    r5 = (u32)param_2;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)fl_; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c059794  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c059796  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c059798  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c05979a  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c05979c  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c05979e  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c0597a0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0597a2  mov.w @(0x8c0597c8),r0 */
    /* 8c0597a4  add r0,r15 */
    r15 += 0xfffffefcu;
    /* 8c0597a6  mov r5,r12 */
    r12 = r5;
    /* 8c0597a8  mov.l @(0x8c0597f4),r3 */
    r3 = 0x8c1128c4u;
    /* 8c0597aa  mov r4,r5 */
    r5 = r4;
    /* 8c0597ac  tst r5,r5 */
    t = r4 == 0;
    /* 8c0597ae  mov r4,r11 */
    r11 = r4;
    /* 8c0597b0  bt/s 0x8c0597b8; 8c0597b2  mov.l @r3,r6 */
    r6 = rd32(r3);
    if (t) {
        /* 8c0597b8  tst r6,r6 */
        /* 8c0597ba  bt 0x8c0597f8 */
        if (r6 == 0) {
            /* 8c0597f8  mov #0,r4 */
            r4 = 0x0u;
        } else {
            /* 8c0597bc  bra 0x8c0597fa; 8c0597be  mov.l @(24,r6),r4 */
            r4 = rd32(r6 + 24u);
        }
    } else {
        /* 8c0597b4  bra 0x8c0597fa; 8c0597b6  mov.l @(24,r5),r4 */
        r4 = rd32(r5 + 24u);
    }
    /* 8c0597fa  mov.l @(0x8c059900),r3 */
    /* 8c0597fc  mov r4,r9 */
    r9 = r4;
    /* 8c0597fe  mov.l @(0x8c0598fc),r5 */
    r5 = 0x70000008u;
    /* 8c059800  jsr @r3; 8c059802  mov r11,r4 */
    r4 = r11;
    sh4_set_r(9, r9); sh4_set_r(11, r11); sh4_set_r(12, r12);
    a.r[0] = r11;
    a.r[1] = 0x70000008u;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0;
    a.fr[1] = 0;
    a.rlo[0] = 0;
    a.rlo[1] = 0;
    r0 = tc_call(0x8c077ab2u, &a);
    r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
    /* 8c059804  mov r0,r13 */
    r13 = r0;
    /* 8c059806  tst r13,r13 */
    /* 8c059808  bf 0x8c05980e */
    if (r0 != 0) {
        /* 8c05980e  mov.w @(0x8c0598ec),r0 */
        /* 8c059810  mov.l @(r0,r13),r4 */
        r4 = rd32(r13 + 0x554u);
        /* 8c059812  tst r4,r4 */
        t = r4 == 0;
        /* 8c059814  bt/s 0x8c059856; 8c059816  mov #1,r8 */
        r8 = 0x1u;
        /* 8c059818  mov #92,r0 */
        /* 8c05981a  mov.w @(0x8c0598ee),r3 */
        /* 8c05981c  mov.l @(r0,r4),r2 */
        /* 8c05981e  tst r3,r2 */
        /* 8c059820  bf 0x8c059856 */
        /* 8c059822  cmp/pz r12 */
        /* 8c059824  bf 0x8c059856 */
        if (!t && (rd32(r4 + 0x5cu) & 0x400u) == 0 && (s32)r12 >= 0) {
            /* 8c059826  mov.l @(0x8c059904),r1 */
            /* 8c059828  mov.w @(0x8c0598ec),r0 */
            r0 = 0x554u;
            /* 8c05982a  mov.l @r1,r3 */
            /* 8c05982c  mov.l @(r0,r13),r2 */
            /* 8c05982e  cmp/eq r2,r3 */
            /* 8c059830  bt 0x8c059856 */
            /* 8c059832  mov.l @(0x8c059908),r2 */
            /* 8c059834  cmp/eq r2,r12 */
            /* 8c059836  bt 0x8c059856 */
            if (rd32(0x8c1128c4u) != rd32(r13 + 0x554u) && r12 != 0x7000000bu) {
                /* 8c059838  mov.l @(0x8c05990c),r2 */
                /* 8c05983a  mov.l @(r0,r13),r10 */
                r10 = rd32(r0 + r13);
                /* 8c05983c  mov.l @r2,r3 */
                /* 8c05983e  cmp/eq r3,r10 */
                /* 8c059840  bf 0x8c059848 */
                if (r10 == rd32(0x8c1128c8u)) {
                    /* 8c059842  mov.l @(0x8c059910),r3 */
                    /* 8c059844  jsr @r3; 8c059846  nop */
                    sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
                    a.r[0] = 0;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c077da8u, &a);
                    r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                }
                /* 8c059848  mov #92,r0 */
                /* 8c05984a  mov.w @(0x8c0598ee),r3 */
                /* 8c05984c  mov.l @(r0,r10),r2 */
                /* 8c05984e  mov.l @(0x8c059914),r1 */
                /* 8c059850  or r3,r2 */
                /* 8c059852  mov.l r2,@(r0,r10) */
                wr32(r10 + 0x5cu, (rd32(r10 + 0x5cu) | 0x400u));
                /* 8c059854  mov.l r8,@r1 */
                wr32(0x8c1128ccu, r8);
            }
        }
        /* 8c059856  mov.l @(0x8c059918),r3 */
        /* 8c059858  cmp/ge r3,r12 */
        /* 8c05985a  bf 0x8c05986e */
        /* 8c05985c  mov.l @(0x8c05991c),r1 */
        /* 8c05985e  cmp/ge r1,r12 */
        /* 8c059860  bt 0x8c05986e */
        if ((s32)r12 >= (s32)0x70000013u && (s32)r12 < (s32)0x7000002du) {
            /* 8c059862  mov.l @(0x8c059928),r3 */
            /* 8c059864  mov r12,r5 */
            r5 = r12;
            /* 8c059866  mov.l @(0x8c059924),r6 */
            r6 = 0xff9f9f9fu;
            /* 8c059868  mov.l @(0x8c059920),r7 */
            r7 = 0xffc70000u;
            /* 8c05986a  jsr @r3; 8c05986c  mov r11,r4 */
            r4 = r11;
            sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
            a.r[0] = r11;
            a.r[1] = r12;
            a.r[2] = 0xff9f9f9fu;
            a.r[3] = 0xffc70000u;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c0779ceu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        }
        /* 8c05986e  mov.w @(0x8c0598f0),r0 */
        /* 8c059870  mov.l @(0x8c05992c),r10 */
        r10 = 0x8c0fc48cu;
        /* 8c059872  mov.l @(r0,r13),r3 */
        r3 = rd32(r13 + 0x5a8u);
        /* 8c059874  mov.l @(0x8c059930),r2 */
        r2 = 0x8c0a7c08u;
        /* 8c059876  tst r3,r3 */
        t = r3 == 0;
        /* 8c059878  bf/s 0x8c0598dc; 8c05987a  mov.l @r2,r4 */
        r4 = rd32(r2);
        do {
            if (t) {
                /* 8c05987c  cmp/pz r12 */
                /* 8c05987e  bf 0x8c059884 */
                if ((s32)r12 < 0) {
                    /* 8c059884  mov.l @(0x8c059934),r1 */
                    /* 8c059886  mov.l @r1,r0 */
                    /* 8c059888  cmp/eq #-1,r0 */
                    /* 8c05988a  bt 0x8c059890 */
                    if (rd32(0x8c0ad6b8u) == 0xffffffffu) {
                        /* 8c059890  mov.w @(0x8c0598f2),r0 */
                        /* 8c059892  mov.l @(r0,r13),r0 */
                        /* 8c059894  tst #0x08,r0 */
                        /* 8c059896  bt 0x8c05989c */
                        if ((rd32(r13 + 0x59cu) & 0x08u) == 0) {
                            /* 8c05989c  mov.l @(0x8c059938),r3 */
                            /* 8c05989e  mov.w @(0x8c0598f4),r0 */
                            /* 8c0598a0  fmov.s @r3,fr2 */
                            /* 8c0598a2  fmov.s @(r0,r13),fr3 */
                            /* 8c0598a4  fcmp/gt fr2,fr3 */
                            /* 8c0598a6  bf 0x8c0598ac */
                            if (!(rdf32(r13 + 0x588u) > rdf32(0x8c0a7804u))) {
                                /* 8c0598ac  mov.l @(0x8c059938),r2 */
                                /* 8c0598ae  mov.w @(0x8c0598f6),r0 */
                                /* 8c0598b0  fmov.s @r2,fr2 */
                                /* 8c0598b2  fmov.s @(r0,r13),fr3 */
                                /* 8c0598b4  fcmp/gt fr3,fr2 */
                                /* 8c0598b6  bf 0x8c0598bc */
                                if (!(rdf32(0x8c0a7804u) > rdf32(r13 + 0x590u))) {
                                    /* 8c0598bc  mov.l @(0x8c05993c),r3 */
                                    /* 8c0598be  mov.w @(0x8c0598f8),r0 */
                                    /* 8c0598c0  fmov.s @r3,fr2 */
                                    /* 8c0598c2  fmov.s @(r0,r13),fr3 */
                                    /* 8c0598c4  fcmp/gt fr2,fr3 */
                                    /* 8c0598c6  bf 0x8c0598cc */
                                    if (!(rdf32(r13 + 0x58cu) > rdf32(0x8c0a7808u))) {
                                        /* 8c0598cc  mov.l @(0x8c05993c),r2 */
                                        /* 8c0598ce  mov.w @(0x8c0598fa),r0 */
                                        /* 8c0598d0  fmov.s @r2,fr2 */
                                        /* 8c0598d2  fmov.s @(r0,r13),fr3 */
                                        /* 8c0598d4  fcmp/gt fr3,fr2 */
                                        /* 8c0598d6  bf 0x8c0598dc */
                                        if (!(rdf32(0x8c0a7808u) > rdf32(r13 + 0x594u))) break;
                                        /* 8c0598d8  bra 0x8c059a5c; 8c0598da  nop */
                                    } else {
                                        /* 8c0598c8  bra 0x8c059a5c; 8c0598ca  nop */
                                    }
                                } else {
                                    /* 8c0598b8  bra 0x8c059a5c; 8c0598ba  nop */
                                }
                            } else {
                                /* 8c0598a8  bra 0x8c059a5c; 8c0598aa  nop */
                            }
                        } else {
                            /* 8c059898  bra 0x8c059a5c; 8c05989a  nop */
                        }
                    } else {
                        /* 8c05988c  bra 0x8c059a5c; 8c05988e  nop */
                    }
                } else {
                    /* 8c059880  bra 0x8c059a5c; 8c059882  nop */
                }
                /* 8c059a5c  tst r4,r4 */
                /* 8c059a5e  bt 0x8c059a7c */
                if (r4 == 0) {
                    fl_ = 1u;
                    break;
                }
                /* 8c059a60  mov #96,r0 */
                r0 = 0x60u;
                /* 8c059a62  mov.l @(0x8c059b3c),r4 */
                r4 = 0x8c0fcf10u;
                /* 8c059a64  mov.l @(r0,r11),r2 */
                /* 8c059a66  mov #-3,r3 */
                /* 8c059a68  mov.l @(0x8c059b40),r1 */
                /* 8c059a6a  and r3,r2 */
                r2 = rd32(r11 + 0x60u) & 0xfffffffdu;
                /* 8c059a6c  jsr @r1; 8c059a6e  mov.l r2,@(r0,r11) */
                wr32(r0 + r11, r2);
                sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
                a.r[0] = 0x8c0fcf10u;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c054cfcu, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c059a70  mov.l @(0x8c059b48),r0 */
                /* 8c059a72  mov #0,r1 */
                /* 8c059a74  mov.l @(0x8c059b44),r2 */
                /* 8c059a76  mov #-1,r3 */
                /* 8c059a78  mov.l r3,@r2 */
                wr32(0x8c0ad6b8u, 0xffffffffu);
                /* 8c059a7a  mov.l r1,@r0 */
                wr32(0x8c0a7c08u, 0x0u);
                fl_ = 1u;
                break;
            }
        } while (0);
        if (fl_ == 1u) {
            fl_ = 0u;
        } else {
            /* 8c0598dc  tst r4,r4 */
            /* 8c0598de  bf 0x8c05999e */
            if (r4 == 0) {
                /* 8c0598e0  mov #96,r0 */
                r0 = 0x60u;
                /* 8c0598e2  mov.l @(r0,r11),r2 */
                /* 8c0598e4  mov #2,r3 */
                /* 8c0598e6  or r3,r2 */
                r2 = rd32(r11 + 0x60u) | 0x2u;
                /* 8c0598e8  bra 0x8c059940; 8c0598ea  mov.l r2,@(r0,r11) */
                wr32(r0 + r11, r2);
                /* 8c059940  mov.l @(0x8c059a20),r1 */
                /* 8c059942  mov.l @(0x8c059a1c),r4 */
                r4 = 0x8c0fcf10u;
                /* 8c059944  jsr @r1; 8c059946  nop */
                sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
                a.r[0] = 0x8c0fcf10u;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c054cecu, &a);
                /* 8c059948  mov.l @(0x8c059a24),r12 */
                r12 = 0x8c0fcf48u;
                /* 8c05994a  mov.l @r12,r3 */
                /* 8c05994c  tst r3,r3 */
                /* 8c05994e  bf 0x8c059994 */
                if (rd32(0x8c0fcf48u) == 0) {
                    /* 8c059950  mov.l @(0x8c059a28),r3 */
                    /* 8c059952  jsr @r3; 8c059954  mov #56,r4 */
                    r4 = 0x38u;
                    sh4_set_r(12, r12);
                    a.r[0] = 0x38u;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c04f0ccu, &a);
                    r8 = sh4_r(8); r12 = sh4_r(12);
                    /* 8c059956  mov r0,r2 */
                    /* 8c059958  tst r2,r2 */
                    t = r0 == 0;
                    /* 8c05995a  bt/s 0x8c059990; 8c05995c  mov.l r0,@r12 */
                    wr32(r12, r0);
                    if (t) {
                        /* 8c059990  mov.l @(0x8c059a1c),r0 */
                        /* 8c059992  mov.l r0,@r12 */
                        wr32(r12, 0x8c0fcf10u);
                    } else {
                        /* 8c05995e  mov.l @(0x8c059a2c),r3 */
                        /* 8c059960  mov.l @(0x8c059a30),r4 */
                        r4 = 0x8c0ad410u;
                        /* 8c059962  mov.l @(0x8c059a34),r2 */
                        /* 8c059964  mov.l r8,@r3 */
                        wr32(0x8c0fce00u, r8);
                        /* 8c059966  jsr @r2; 8c059968  mov.l @r12,r5 */
                        r5 = rd32(r12);
                        a.r[0] = 0x8c0ad410u;
                        a.r[1] = r5;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.rlo[0] = 0;
                        a.rlo[1] = 0;
                        r0 = tc_call(0x8c054c50u, &a);
                        r12 = sh4_r(12);
                        /* 8c05996a  tst r0,r0 */
                        /* 8c05996c  bt 0x8c05997e */
                        if (r0 == 0) {
                            /* 8c05997e  mov.l @(0x8c059a3c),r2 */
                            /* 8c059980  jsr @r2; 8c059982  mov.l @r12,r4 */
                            r4 = rd32(r12);
                            a.r[0] = r4;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c04f102u, &a);
                            r12 = sh4_r(12);
                            /* 8c059984  mov.l @(0x8c059a1c),r3 */
                            /* 8c059986  mov.l r3,@r12 */
                            wr32(r12, 0x8c0fcf10u);
                        } else {
                            /* 8c05996e  mov.l @(0x8c059a38),r2 */
                            /* 8c059970  mov #3,r5 */
                            /* 8c059972  fldi0 fr4 */
                            fr4 = 0.0f;
                            /* 8c059974  fldi0 fr5 */
                            fr5 = 0.0f;
                            /* 8c059976  jsr @r2; 8c059978  mov.l @r12,r4 */
                            r4 = rd32(r12);
                            a.r[0] = r4;
                            a.r[1] = 0x3u;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = fr4;
                            a.fr[1] = fr5;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c054d26u, &a);
                            r12 = sh4_r(12);
                            /* 8c05997a  bra 0x8c059988; 8c05997c  nop */
                        }
                        /* 8c059988  mov.l @(0x8c059a2c),r1 */
                        r1 = 0x8c0fce00u;
                        /* 8c05998a  mov #0,r2 */
                        r2 = 0x0u;
                        /* 8c05998c  bra 0x8c059994; 8c05998e  mov.l r2,@r1 */
                        wr32(r1, r2);
                    }
                }
                /* 8c059994  mov.l @(0x8c059a40),r3 */
                /* 8c059996  jsr @r3; 8c059998  mov.l @r12,r4 */
                r4 = rd32(r12);
                sh4_set_r(12, r12);
                a.r[0] = r4;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c054cfcu, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                /* 8c05999a  mov.l @(0x8c059a44),r2 */
                /* 8c05999c  mov.l r8,@r2 */
                wr32(0x8c0a7c08u, r8);
            }
            /* 8c05999e  mov.l @r10,r0 */
            /* 8c0599a0  tst #0x03,r0 */
            /* 8c0599a2  bt 0x8c059a0a */
            if ((rd32(r10) & 0x03u) == 0) {
                /* 8c059a0a  mov.w @(0x8c059a14),r0 */
                /* 8c059a0c  mov #0,r1 */
                /* 8c059a0e  mov.l r1,@(r0,r13) */
                wr32(r13 + 0x5a8u, 0x0u);
            } else {
                /* 8c0599a4  mov.l @(0x8c059a48),r2 */
                /* 8c0599a6  mov #-2,r3 */
                /* 8c0599a8  mov.w @(0x8c059a14),r0 */
                /* 8c0599aa  mov.l r8,@(r0,r13) */
                wr32(r13 + 0x5a8u, r8);
                /* 8c0599ac  mov.l r3,@r2 */
                wr32(0x8c0ad6b8u, 0xfffffffeu);
                /* 8c0599ae  mov.l @(0x8c059a4c),r3 */
                /* 8c0599b0  mov.l @r3,r1 */
                /* 8c0599b2  tst r1,r1 */
                /* 8c0599b4  bt 0x8c059a02 */
                if (rd32(0x8c0a7c0cu) != 0) {
                    /* 8c0599b6  mov.l @(0x8c059a50),r1 */
                    /* 8c0599b8  mov #60,r0 */
                    /* 8c0599ba  fmov.s @(r0,r11),fr3 */
                    /* 8c0599bc  fmov.s @r1,fr2 */
                    /* 8c0599be  mov.l @(0x8c059a54),r2 */
                    /* 8c0599c0  fsub fr3,fr2 */
                    fr2 = rdf32(0x8c0a7804u) - rdf32(r11 + 0x3cu);
                    /* 8c0599c2  fldi1 fr3 */
                    fr3 = 1.0f;
                    /* 8c0599c4  fadd fr3,fr3 */
                    fr3 = fr3 + fr3;
                    /* 8c0599c6  fmov.s @r2,fr1 */
                    fr1 = rdf32(0x8c0fcdf8u);
                    /* 8c0599c8  mov.w @(0x8c059a16),r0 */
                    r0 = 0x570u;
                    /* 8c0599ca  mov.l @(r0,r13),r3 */
                    r3 = rd32(r13 + 0x570u);
                    /* 8c0599cc  fmul fr3,fr1 */
                    /* 8c0599ce  fdiv fr1,fr2 */
                    /* 8c0599d0  ftrc fr2,fpul */
                    fpul = (u32)sh4_ftrc((fr2 / (fr1 * fr3)));
                    /* 8c0599d2  sts fpul,r4 */
                    r4 = fpul;
                    /* 8c0599d4  cmp/eq r3,r4 */
                    /* 8c0599d6  bt 0x8c059a02 */
                    if (r4 != r3) {
                        /* 8c0599d8  tst r4,r4 */
                        t = r4 == 0;
                        /* 8c0599da  bf/s 0x8c0599e2; 8c0599dc  mov.l r4,@(r0,r13) */
                        wr32(r0 + r13, r4);
                        if (!t) {
                            /* 8c0599e2  mov.l @(36,r11),r2 */
                            /* 8c0599e4  lds r2,fpul */
                            /* 8c0599e6  float fpul,fr2 */
                            /* 8c0599e8  lds r4,fpul */
                            /* 8c0599ea  float fpul,fr1 */
                            /* 8c0599ec  fdiv fr1,fr2 */
                            fr2 = ((f32)(s32)rd32(r11 + 36u)) / ((f32)(s32)r4);
                        } else {
                            /* 8c0599de  bra 0x8c0599ee; 8c0599e0  fldi1 fr2 */
                            fr2 = 1.0f;
                        }
                        /* 8c0599ee  mov.w @(0x8c059a18),r0 */
                        r0 = 0x574u;
                        /* 8c0599f0  fmov.s fr2,@(r0,r13) */
                        wrf32(r0 + r13, fr2);
                        /* 8c0599f2  add #16,r0 */
                        /* 8c0599f4  mov.l @(r0,r13),r7 */
                        r7 = rd32(r13 + 0x584u);
                        /* 8c0599f6  add #-4,r0 */
                        /* 8c0599f8  mov.l @(r0,r13),r6 */
                        r6 = rd32(r13 + 0x580u);
                        /* 8c0599fa  add #-8,r0 */
                        /* 8c0599fc  mov.l @(r0,r13),r5 */
                        r5 = rd32(r13 + 0x578u);
                        /* 8c0599fe  bsr 0x8c0594c0; 8c059a00  mov r13,r4 */
                        r4 = r13;
                        sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(13, r13);
                        a.r[0] = r13;
                        a.r[1] = r5;
                        a.r[2] = r6;
                        a.r[3] = r7;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.rlo[0] = 0;
                        a.rlo[1] = 0;
                        r0 = tc_call(0x8c0594c0u, &a);
                        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r13 = sh4_r(13);
                    }
                }
                /* 8c059a02  mov.l @(0x8c059a58),r3 */
                r3 = 0x8c0a7814u;
                /* 8c059a04  fldi0 fr3 */
                fr3 = 0.0f;
                /* 8c059a06  bra 0x8c059a10; 8c059a08  fmov.s fr3,@r3 */
                wrf32(r3, fr3);
            }
            /* 8c059a10  bra 0x8c059a7c; 8c059a12  mov #-1,r12 */
            r12 = 0xffffffffu;
        }
        /* 8c059a7c  mov.l @r10,r0 */
        /* 8c059a7e  mov.w @(0x8c059b2e),r2 */
        /* 8c059a80  mov.l @(0x8c059b4c),r3 */
        /* 8c059a82  and #0x03,r0 */
        r0 = rd32(r10) & 0x03u;
        /* 8c059a84  tst r9,r2 */
        t = (0x800u & r9) == 0;
        /* 8c059a86  mov.l r0,@r3 */
        wr32(0x8c0a7c0cu, r0);
        /* 8c059a88  bt 0x8c059a8e */
        if (!t) {
            /* 8c059a8a  bsr 0x8c0592c0; 8c059a8c  mov r13,r4 */
            r4 = r13;
            sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
            a.r[0] = r13;
            a.r[1] = 0;
            a.r[2] = 0;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.rlo[0] = 0;
            a.rlo[1] = 0;
            r0 = tc_call(0x8c0592c0u, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
        }
        /* 8c059a8e  mov r12,r0 */
        r0 = r12;
        /* 8c059a90  nop */
        /* 8c059a92  mov.l @(0x8c059b50),r1 */
        /* 8c059a94  cmp/eq r1,r0 */
        /* 8c059a96  bt 0x8c059acc */
        do {
            if (r12 == 0x70000008u) {
                /* 8c059acc  mov.w @(0x8c059b30),r0 */
                /* 8c059ace  mov.l @(0x8c059b50),r3 */
                /* 8c059ad0  mov.l r3,@(r0,r13) */
                wr32(r13 + 0x598u, 0x70000008u);
                /* 8c059ad2  bsr 0x8c059214; 8c059ad4  mov r13,r4 */
                r4 = r13;
                sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                a.r[0] = r13;
                a.r[1] = 0;
                a.r[2] = 0;
                a.r[3] = 0;
                a.fr[0] = 0;
                a.fr[1] = 0;
                a.rlo[0] = 0;
                a.rlo[1] = 0;
                r0 = tc_call(0x8c059214u, &a);
                r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c059ad6  mov.w @(0x8c059b32),r2 */
                /* 8c059ad8  tst r9,r2 */
                /* 8c059ada  bf 0x8c059ae0 */
                if ((0x1000u & r9) != 0) {
                    /* 8c059ae0  mov.w @(0x8c059b34),r0 */
                    /* 8c059ae2  mov.l @(r0,r13),r4 */
                    r4 = rd32(r13 + 0x560u);
                    /* 8c059ae4  mov.w @(0x8c059b36),r0 */
                    /* 8c059ae6  mov.l @(r0,r4),r3 */
                    /* 8c059ae8  add #-36,r0 */
                    /* 8c059aea  mov.l @(r0,r4),r2 */
                    /* 8c059aec  mov.l @(16,r3),r1 */
                    /* 8c059aee  cmp/ge r2,r1 */
                    /* 8c059af0  bf 0x8c059af6 */
                    if ((s32)rd32(rd32(r4 + 0x230u) + 16u) < (s32)rd32(r4 + 0x20cu)) {
                        /* 8c059af6  mov.l @(0x8c059b6c),r3 */
                        /* 8c059af8  mov.w @(0x8c059b34),r0 */
                        r0 = 0x560u;
                        /* 8c059afa  jsr @r3; 8c059afc  mov.l @(r0,r13),r4 */
                        r4 = rd32(r0 + r13);
                        a.r[0] = r4;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.rlo[0] = 0;
                        a.rlo[1] = 0;
                        r0 = tc_call(0x8c07647cu, &a);
                        r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c059afe  mov r0,r4 */
                        r4 = r0;
                        /* 8c059b00  tst r4,r4 */
                        /* 8c059b02  bf 0x8c059b08 */
                        if (r0 != 0) {
                            /* 8c059b08  mov.l @(0x8c059b70),r3 */
                            /* 8c059b0a  mov r4,r1 */
                            /* 8c059b0c  mov.w @(0x8c059b38),r0 */
                            r0 = 0x300u;
                            /* 8c059b0e  jsr @r3; 8c059b10  add r13,r0 */
                            r0 += r13;
                            a.r[0] = 0;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.rlo[0] = r0;
                            a.rlo[1] = r4;
                            r0 = tc_call(0x8c067e88u, &a);
                            r13 = sh4_r(13);
                            /* 8c059b12  bsr 0x8c05926a; 8c059b14  mov r13,r4 */
                            r4 = r13;
                            a.r[0] = r13;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c05926au, &a);
                            r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c059b16  bra 0x8c059c16; 8c059b18  nop */
                        } else {
                            /* 8c059b04  bra 0x8c059c16; 8c059b06  nop */
                        }
                    } else {
                        /* 8c059af2  bra 0x8c059c16; 8c059af4  nop */
                    }
                } else {
                    /* 8c059adc  bra 0x8c059c16; 8c059ade  nop */
                }
            } else {
                /* 8c059a98  mov.l @(0x8c059b54),r1 */
                /* 8c059a9a  cmp/eq r1,r0 */
                /* 8c059a9c  bt 0x8c059b1a */
                if (r0 == 0x70000009u) {
                    /* 8c059b1a  mov.w @(0x8c059b30),r0 */
                    r0 = 0x598u;
                    /* 8c059b1c  mov.l @(0x8c059b54),r4 */
                    r4 = 0x70000009u;
                    /* 8c059b1e  mov.l @(r0,r13),r2 */
                    /* 8c059b20  cmp/eq r4,r2 */
                    /* 8c059b22  bt 0x8c059c16 */
                    if (rd32(r13 + 0x598u) != 0x70000009u) {
                        /* 8c059b24  mov.l r4,@(r0,r13) */
                        wr32(r0 + r13, r4);
                        /* 8c059b26  bsr 0x8c059214; 8c059b28  mov r13,r4 */
                        r4 = r13;
                        sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = r13;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.rlo[0] = 0;
                        a.rlo[1] = 0;
                        r0 = tc_call(0x8c059214u, &a);
                        r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                        /* 8c059b2a  bra 0x8c059c16; 8c059b2c  nop */
                    }
                } else {
                    /* 8c059a9e  mov.l @(0x8c059b58),r1 */
                    /* 8c059aa0  cmp/eq r1,r0 */
                    /* 8c059aa2  bt 0x8c059b74 */
                    if (r0 == 0x70000012u) {
                        /* 8c059b74  mov.w @(0x8c059c4c),r1 */
                        /* 8c059b76  mov r15,r0 */
                        r0 = r15;
                        /* 8c059b78  mov.l @(0x8c059c5c),r3 */
                        /* 8c059b7a  add r13,r1 */
                        r1 = 0x100u + r13;
                        /* 8c059b7c  jsr @r3; 8c059b7e  add #4,r0 */
                        r0 += 4u;
                        sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                        a.r[0] = 0;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.rlo[0] = r0;
                        a.rlo[1] = r1;
                        r0 = tc_call(0x8c067e88u, &a);
                        r13 = sh4_r(13);
                        /* 8c059b80  mov.l @(0x8c059c5c),r2 */
                        /* 8c059b82  mov r13,r1 */
                        /* 8c059b84  mov.w @(0x8c059c4c),r0 */
                        r0 = 0x100u;
                        /* 8c059b86  jsr @r2; 8c059b88  add r13,r0 */
                        r0 += r13;
                        a.r[0] = 0;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.rlo[0] = r0;
                        a.rlo[1] = r13;
                        r0 = tc_call(0x8c067e88u, &a);
                        r13 = sh4_r(13);
                        /* 8c059b8a  mov.l @(0x8c059c5c),r3 */
                        /* 8c059b8c  mov r15,r1 */
                        /* 8c059b8e  add #4,r1 */
                        r1 = r15 + 4u;
                        /* 8c059b90  jsr @r3; 8c059b92  mov r13,r0 */
                        r0 = r13;
                        a.r[0] = 0;
                        a.r[1] = 0;
                        a.r[2] = 0;
                        a.r[3] = 0;
                        a.fr[0] = 0;
                        a.fr[1] = 0;
                        a.rlo[0] = r13;
                        a.rlo[1] = r1;
                        r0 = tc_call(0x8c067e88u, &a);
                        r8 = sh4_r(8); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
                    } else {
                        /* 8c059aa4  mov.l @(0x8c059b5c),r1 */
                        /* 8c059aa6  cmp/eq r1,r0 */
                        /* 8c059aa8  bt 0x8c059b94 */
                        if (r0 != 0x7000000cu) {
                            /* 8c059aaa  mov.l @(0x8c059b60),r1 */
                            /* 8c059aac  cmp/eq r1,r0 */
                            /* 8c059aae  bf 0x8c059ab4 */
                            if (r0 != 0x7000000eu) {
                                /* 8c059ab4  mov.l @(0x8c059b64),r1 */
                                /* 8c059ab6  cmp/eq r1,r0 */
                                /* 8c059ab8  bf 0x8c059abe */
                                if (r0 != 0x7000000du) {
                                    /* 8c059abe  mov.l @(0x8c059b68),r1 */
                                    /* 8c059ac0  cmp/eq r1,r0 */
                                    /* 8c059ac2  bf 0x8c059ac8 */
                                    if (r0 != 0x7000000bu) {
                                        /* 8c059ac8  bra 0x8c059c16; 8c059aca  nop */
                                        break;
                                    }
                                    /* 8c059ac4  bra 0x8c059bc6; 8c059ac6  nop */
                                    /* 8c059bc6  mov.w @(0x8c059c54),r0 */
                                    /* 8c059bc8  mov.l @(r0,r13),r3 */
                                    /* 8c059bca  mov.l r3,@r15 */
                                    wr32(r15, rd32(r13 + 0x554u));
                                    /* 8c059bcc  mov.l @(0x8c059c68),r3 */
                                    /* 8c059bce  mov.l @r15,r1 */
                                    /* 8c059bd0  mov.l @r3,r2 */
                                    /* 8c059bd2  cmp/eq r2,r1 */
                                    /* 8c059bd4  bf 0x8c059bdc */
                                    if (rd32(r15) == rd32(0x8c1128c8u)) {
                                        /* 8c059bd6  mov.l @(0x8c059c6c),r1 */
                                        /* 8c059bd8  jsr @r1; 8c059bda  nop */
                                        sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                        a.r[0] = 0;
                                        a.r[1] = 0;
                                        a.r[2] = 0;
                                        a.r[3] = 0;
                                        a.fr[0] = 0;
                                        a.fr[1] = 0;
                                        a.rlo[0] = 0;
                                        a.rlo[1] = 0;
                                        r0 = tc_call(0x8c077da8u, &a);
                                        r8 = sh4_r(8); r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13);
                                    }
                                    /* 8c059bdc  mov.l @r15,r3 */
                                    r3 = rd32(r15);
                                    /* 8c059bde  mov #92,r0 */
                                    /* 8c059be0  mov.w @(0x8c059c56),r2 */
                                    /* 8c059be2  mov.l @(r0,r3),r1 */
                                    /* 8c059be4  and r2,r1 */
                                    /* 8c059be6  mov.l @(0x8c059c74),r2 */
                                    /* 8c059be8  mov.l r1,@(r0,r3) */
                                    wr32(r3 + 0x5cu, (rd32(r3 + 0x5cu) & 0xfffffbffu));
                                    /* 8c059bea  mov.w @(0x8c059c54),r0 */
                                    r0 = 0x554u;
                                    /* 8c059bec  mov.l @(0x8c059c70),r3 */
                                    /* 8c059bee  mov.l r8,@r3 */
                                    wr32(0x8c1128ccu, r8);
                                    /* 8c059bf0  mov.l @(r0,r13),r1 */
                                    r1 = rd32(r13 + 0x554u);
                                    /* 8c059bf2  mov.l @(0x8c059c78),r3 */
                                    /* 8c059bf4  mov.l r1,@r2 */
                                    wr32(0x8c1128c4u, r1);
                                    /* 8c059bf6  jsr @r3; 8c059bf8  mov.l @(r0,r13),r4 */
                                    r4 = rd32(r0 + r13);
                                    sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                                    a.r[0] = r4;
                                    a.r[1] = 0;
                                    a.r[2] = 0;
                                    a.r[3] = 0;
                                    a.fr[0] = 0;
                                    a.fr[1] = 0;
                                    a.rlo[0] = 0;
                                    a.rlo[1] = 0;
                                    r0 = tc_call(0x8c07c8d8u, &a);
                                    r13 = sh4_r(13);
                                    /* 8c059bfa  mov.l @(0x8c059c80),r3 */
                                    /* 8c059bfc  mov.w @(0x8c059c54),r0 */
                                    r0 = 0x554u;
                                    /* 8c059bfe  mov.l @(0x8c059c7c),r5 */
                                    r5 = 0x7000000au;
                                    /* 8c059c00  jsr @r3; 8c059c02  mov.l @(r0,r13),r4 */
                                    r4 = rd32(r0 + r13);
                                    a.r[0] = r4;
                                    a.r[1] = 0x7000000au;
                                    a.r[2] = 0;
                                    a.r[3] = 0;
                                    a.fr[0] = 0;
                                    a.fr[1] = 0;
                                    a.rlo[0] = 0;
                                    a.rlo[1] = 0;
                                    r0 = tc_call(0x8c076ac2u, &a);
                                    r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                    /* 8c059c04  mov.l @r10,r2 */
                                    r2 = rd32(r10);
                                    /* 8c059c06  mov.l @(0x8c059c84),r8 */
                                    r8 = 0x8c04f1feu;
                                    /* 8c059c08  tst r2,r2 */
                                    /* 8c059c0a  bt 0x8c059c16 */
                                    if (r2 == 0) break;
                                    for (;;) {
                                        /* 8c059c0c  jsr @r8; 8c059c0e  nop */
                                        sh4_set_r(8, r8);
                                        a.r[0] = r4;
                                        a.r[1] = r5;
                                        a.r[2] = r6;
                                        a.r[3] = r7;
                                        a.fr[0] = fr4;
                                        a.fr[1] = fr5;
                                        a.rlo[0] = r0;
                                        a.rlo[1] = r1;
                                        r0 = tc_call(r8, &a);
                                        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                                        /* 8c059c10  mov.l @r10,r3 */
                                        /* 8c059c12  tst r3,r3 */
                                        /* 8c059c14  bf 0x8c059c0c */
                                        if (rd32(r10) == 0) {
                                            fl_ = 2u;
                                            break;
                                        }
                                    }
                                    if (fl_ == 2u) {
                                        fl_ = 0u;
                                        break;
                                    }
                                } else {
                                    /* 8c059aba  bra 0x8c059bbe; 8c059abc  nop */
                                }
                            } else {
                                /* 8c059ab0  bra 0x8c059bae; 8c059ab2  nop */
                                /* 8c059bae  mov.w @(0x8c059c52),r0 */
                                r0 = 0x564u;
                                /* 8c059bb0  mov.l @(r0,r13),r1 */
                                /* 8c059bb2  tst r1,r1 */
                                /* 8c059bb4  bt 0x8c059bbe */
                                if (rd32(r13 + 0x564u) != 0) {
                                    /* 8c059bb6  mov.l @(0x8c059c64),r3 */
                                    /* 8c059bb8  mov.l @(r0,r13),r1 */
                                    r1 = rd32(r0 + r13);
                                    /* 8c059bba  mov.b @r3+,r2 */
                                    r2 = (u32)(s32)(s8)rd8(0x8c0a0970u);
                                    r3 = 0x8c0a0971u;
                                    /* 8c059bbc  mov.b r2,@r1 */
                                    wr8(r1, (u8)r2);
                                }
                            }
                            /* 8c059bbe  bsr 0x8c0592c0; 8c059bc0  mov r13,r4 */
                            r4 = r13;
                            sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                            a.r[0] = r13;
                            a.r[1] = 0;
                            a.r[2] = 0;
                            a.r[3] = 0;
                            a.fr[0] = 0;
                            a.fr[1] = 0;
                            a.rlo[0] = 0;
                            a.rlo[1] = 0;
                            r0 = tc_call(0x8c0592c0u, &a);
                            r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                            /* 8c059bc2  bra 0x8c059c16; 8c059bc4  nop */
                            break;
                        }
                    }
                    /* 8c059b94  mov.l @(0x8c059c60),r2 */
                    /* 8c059b96  jsr @r2; 8c059b98  mov r13,r4 */
                    r4 = r13;
                    sh4_set_r(8, r8); sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13);
                    a.r[0] = r13;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c04ca3cu, &a);
                    r13 = sh4_r(13);
                    /* 8c059b9a  mov r0,r1 */
                    r1 = r0;
                    /* 8c059b9c  mov.l @(0x8c059c5c),r3 */
                    /* 8c059b9e  mov.w @(0x8c059c4e),r0 */
                    r0 = 0x300u;
                    /* 8c059ba0  jsr @r3; 8c059ba2  add r13,r0 */
                    r0 += r13;
                    a.r[0] = 0;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.rlo[0] = r0;
                    a.rlo[1] = r1;
                    r0 = tc_call(0x8c067e88u, &a);
                    r13 = sh4_r(13);
                    /* 8c059ba4  bsr 0x8c0593b2; 8c059ba6  mov r13,r4 */
                    r4 = r13;
                    a.r[0] = r13;
                    a.r[1] = 0;
                    a.r[2] = 0;
                    a.r[3] = 0;
                    a.fr[0] = 0;
                    a.fr[1] = 0;
                    a.rlo[0] = 0;
                    a.rlo[1] = 0;
                    r0 = tc_call(0x8c0593b2u, &a);
                    r9 = sh4_r(9); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                    /* 8c059ba8  mov.w @(0x8c059c50),r3 */
                    r3 = 0x1800u;
                    /* 8c059baa  bra 0x8c059c16; 8c059bac  or r3,r9 */
                    r9 |= r3;
                }
            }
        } while (0);
        /* 8c059c16  mov.l @(0x8c059c88),r2 */
        /* 8c059c18  cmp/ge r2,r12 */
        /* 8c059c1a  bf 0x8c059c26 */
        /* 8c059c1c  mov.l @(0x8c059c8c),r1 */
        /* 8c059c1e  cmp/gt r1,r12 */
        /* 8c059c20  bt 0x8c059c26 */
        if ((s32)r12 >= (s32)0x70000008u && (s32)r12 <= (s32)0x7000003au) {
            /* 8c059c22  mov.w @(0x8c059c58),r0 */
            /* 8c059c24  mov.l @(r0,r13),r12 */
            r12 = rd32(r13 + 0x5a0u);
        }
        /* 8c059c26  mov.w @(0x8c059c58),r0 */
        /* 8c059c28  mov.l @(r0,r13),r3 */
        /* 8c059c2a  cmp/eq r3,r12 */
        /* 8c059c2c  bf 0x8c059c32 */
        if (r12 == rd32(r13 + 0x5a0u)) {
            /* 8c059c2e  mov.l @(0x8c059c74),r1 */
            /* 8c059c30  mov.l r11,@r1 */
            wr32(0x8c1128c4u, r11);
        }
    } else {
        /* 8c05980a  bra 0x8c059c32; 8c05980c  nop */
    }
    /* 8c059c32  mov.l r9,@(24,r11) */
    wr32(r11 + 24u, r9);
    /* 8c059c34  mov r12,r0 */
    r0 = r12;
    /* 8c059c36  nop */
    /* 8c059c38  mov.w @(0x8c059c5a),r1 */
    /* 8c059c3a  add r1,r15 */
    r15 += 0x104u;
    /* 8c059c3c  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c059c3e  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c059c40  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c059c42  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c059c44  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c059c46  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c059c48  rts; 8c059c4a  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return (s32)r0;
}
