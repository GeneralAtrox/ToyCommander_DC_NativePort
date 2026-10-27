#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c093aa4(f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr12 = 0.0f, fr13 = 0.0f, fr14 = 0.0f, fr15 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr12 = sh4_fr(12);
    fr13 = sh4_fr(13);
    fr14 = sh4_fr(14);
    fr15 = sh4_fr(15);
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr12; (void)fr13; (void)fr14; (void)fr15;
    /* 8c093aa4  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c093aa6  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c093aa8  fmov.s fr15,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr15);
    /* 8c093aaa  fmov.s fr14,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr14);
    /* 8c093aac  fmov.s fr13,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr13);
    /* 8c093aae  fmov.s fr12,@-r15 */
    r15 -= 4u;
    wrf32(r15, fr12);
    /* 8c093ab0  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c093ab2  add #-12,r15 */
    r15 -= 12u;
    /* 8c093ab4  mov #8,r0 */
    r0 = 0x8u;
    /* 8c093ab6  fmov fr4,fr5 */
    fr5 = fr4;
    /* 8c093ab8  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c093aba  mov.l @(8,r15),r3 */
    /* 8c093abc  cmp/pz r3 */
    t = (s32)rd32(r15 + 8u) >= 0;
    /* 8c093abe  bt/s 0x8c093ac4; 8c093ac0  mov #0,r4 */
    r4 = 0x0u;
    if (!t) {
        /* 8c093ac2  mov #8,r4 */
        r4 = 0x8u;
    }
    /* 8c093ac4  fldi0 fr3 */
    /* 8c093ac6  fcmp/eq fr3,fr5 */
    t = fr5 == (0.0f);
    /* 8c093ac8  mov #4,r7 */
    r7 = 0x4u;
    /* 8c093aca  bf/s 0x8c093ad2; 8c093acc  mov #1,r6 */
    r6 = 0x1u;
    if (!t) {
        /* 8c093ad2  mov.l @(8,r15),r2 */
        /* 8c093ad4  mov.l @(0x8c093c34),r3 */
        /* 8c093ad6  mov.l @(0x8c093c38),r1 */
        /* 8c093ad8  and r3,r2 */
        r2 = rd32(r15 + 8u) & 0x7fffffffu;
        /* 8c093ada  cmp/eq r1,r2 */
        /* 8c093adc  bf 0x8c093ae4 */
        if (r2 != 0x7f800000u) {
            /* 8c093ae4  fcmp/eq fr5,fr5 */
            /* 8c093ae6  bt 0x8c093aea */
            if (fr5 != fr5) {
                /* 8c093ae8  or r6,r4 */
                r4 |= r6;
            }
        } else {
            /* 8c093ade  mov #2,r0 */
            r0 = 0x2u;
            /* 8c093ae0  bra 0x8c093aea; 8c093ae2  or r0,r4 */
            r4 |= r0;
        }
    } else {
        /* 8c093ace  bra 0x8c093aea; 8c093ad0  or r7,r4 */
        r4 |= r7;
    }
    /* 8c093aea  mov r15,r3 */
    /* 8c093aec  mov.l @(0x8c093c3c),r2 */
    /* 8c093aee  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c093af0  mov.l @r3,r1 */
    /* 8c093af2  tst r2,r1 */
    t = (rd32(r15) & 0x80000000u) == 0;
    /* 8c093af4  bt/s 0x8c093afe; 8c093af6  mov r4,r5 */
    r5 = r4;
    if (!t) {
        /* 8c093af8  fmov.s @r15,fr3 */
        /* 8c093afa  fneg fr3 */
        fr3 = -rdf32(r15);
        /* 8c093afc  fmov.s fr3,@r15 */
        wrf32(r15, fr3);
    }
    /* 8c093afe  tst r4,r6 */
    /* 8c093b00  bt 0x8c093b08 */
    do {
        if ((r6 & r4) == 0) {
            /* 8c093b08  mov r15,r2 */
            /* 8c093b0a  mov.l @r2,r1 */
            r1 = rd32(r15);
            /* 8c093b0c  mov.l @(0x8c093c38),r3 */
            /* 8c093b0e  mov #-23,r2 */
            /* 8c093b10  mov #32,r0 */
            r0 = 0x20u;
            /* 8c093b12  and r3,r1 */
            r1 &= 0x7f800000u;
            /* 8c093b14  shad r2,r1 */
            r1 = (0x80000000u) == 0 ? r1 << (0x9u) : (0x9u) == 0 ? (u32)((s32)r1 >> 31) : (u32)((s32)r1 >> (32u - (0x9u)));
            /* 8c093b16  add #-127,r1 */
            r1 -= 127u;
            /* 8c093b18  cmp/ge r0,r1 */
            t = (s32)r1 >= (s32)0x20u;
            /* 8c093b1a  mov #8,r13 */
            r13 = 0x8u;
            /* 8c093b1c  bf/s 0x8c093b30; 8c093b1e  and r4,r13 */
            r13 &= r4;
            if (!t) {
                /* 8c093b30  tst r7,r4 */
                /* 8c093b32  bt 0x8c093b38 */
                if ((r4 & r7) == 0) {
                    /* 8c093b38  mov.l @(0x8c093c48),r1 */
                    /* 8c093b3a  fmov.s @r15,fr3 */
                    fr3 = rdf32(r15);
                    /* 8c093b3c  fmov.s @r1,fr5 */
                    fr5 = rdf32(0x8c0a3830u);
                    /* 8c093b3e  mov.l @(0x8c093c4c),r3 */
                    r3 = 0x8c0a3850u;
                    /* 8c093b40  fcmp/gt fr3,fr5 */
                    t = fr5 > fr3;
                    /* 8c093b42  bf/s 0x8c093b4e; 8c093b44  fmov.s @r3,fr4 */
                    fr4 = rdf32(r3);
                    if (!t) {
                        /* 8c093b4e  fcmp/eq fr3,fr5 */
                        /* 8c093b50  bf 0x8c093b5c */
                        if (fr5 == fr3) {
                            /* 8c093b52  tst r13,r13 */
                            /* 8c093b54  bt 0x8c093b58 */
                            if (r13 != 0) {
                                /* 8c093b56  fneg fr4 */
                                fr4 = -fr4;
                            }
                            /* 8c093b58  bra 0x8c093c22; 8c093b5a  fmov fr4,fr0 */
                            fr0 = fr4;
                            break;
                        }
                        /* 8c093b5c  mov.l @(0x8c093c54),r2 */
                        /* 8c093b5e  fmov.s @r15,fr3 */
                        fr3 = rdf32(r15);
                        /* 8c093b60  fmov.s @r2,fr2 */
                        fr2 = rdf32(0x8c0a3860u);
                        /* 8c093b62  fadd fr3,fr5 */
                        fr5 = fr5 + fr3;
                        /* 8c093b64  fmov fr4,fr14 */
                        fr14 = fr4;
                        /* 8c093b66  fadd fr3,fr2 */
                        /* 8c093b68  fmov fr2,fr15 */
                        /* 8c093b6a  fdiv fr5,fr15 */
                        fr15 = ((fr2 + fr3)) / fr5;
                    } else {
                        /* 8c093b46  mov.l @(0x8c093c50),r2 */
                        /* 8c093b48  fmov.s @r2,fr14 */
                        fr14 = rdf32(0x8c0a3828u);
                        /* 8c093b4a  bra 0x8c093b6c; 8c093b4c  fmov fr3,fr15 */
                        fr15 = fr3;
                    }
                    /* 8c093b6c  mov.l @(0x8c093c58),r3 */
                    /* 8c093b6e  mov r15,r4 */
                    /* 8c093b70  mov.l @(0x8c093c5c),r2 */
                    /* 8c093b72  add #4,r4 */
                    r4 = r15 + 4u;
                    /* 8c093b74  fmov.s @r3,fr5 */
                    fr5 = rdf32(0x8c0a381cu);
                    /* 8c093b76  jsr @r2; 8c093b78  fmov fr15,fr4 */
                    fr4 = fr15;
                    sh4_set_r(13, r13); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
                    a.r[0] = r4;
                    a.fr[0] = fr4;
                    a.fr[1] = fr5;
                    r0 = tc_call(0x8c093c84u, &a);
                    r13 = sh4_r(13); fr12 = sh4_fr(12); fr14 = sh4_fr(14); fr15 = sh4_fr(15);
                    /* 8c093b7a  mov.l @(4,r15),r0 */
                    r0 = rd32(r15 + 4u);
                    /* 8c093b7c  mov.l @(0x8c093c48),r3 */
                    r3 = 0x8c0a3830u;
                    /* 8c093b7e  mov.l @(0x8c093c60),r14 */
                    r14 = 0x8c0995b4u;
                    /* 8c093b80  cmp/eq #0,r0 */
                    t = r0 == 0x0u;
                    /* 8c093b82  bt/s 0x8c093ba6; 8c093b84  fmov.s @r3,fr13 */
                    fr13 = rdf32(r3);
                    do {
                        if (t) {
                            /* 8c093ba6  bra 0x8c093c12; 8c093ba8  fmov fr15,fr4 */
                            fr4 = fr15;
                        } else {
                            /* 8c093b86  cmp/eq #1,r0 */
                            /* 8c093b88  bt 0x8c093baa */
                            /* 8c093b8a  cmp/eq #2,r0 */
                            /* 8c093b8c  bt 0x8c093baa */
                            if (r0 == 0x1u || r0 == 0x2u) {
                                /* 8c093baa  mov.l @(0x8c093c68),r1 */
                                /* 8c093bac  mov #-2,r4 */
                                r4 = 0xfffffffeu;
                                /* 8c093bae  mov.l @(0x8c093c64),r2 */
                                /* 8c093bb0  fmov.s @r1,fr2 */
                                fr2 = rdf32(0x8c0a3868u);
                                /* 8c093bb2  fmov.s @r2,fr3 */
                                fr3 = rdf32(0x8c0a3808u);
                                /* 8c093bb4  fadd fr15,fr2 */
                                fr2 = fr2 + fr15;
                                /* 8c093bb6  mov.l @(0x8c093c6c),r3 */
                                /* 8c093bb8  fadd fr3,fr14 */
                                fr14 = fr14 + fr3;
                                /* 8c093bba  fmov fr2,fr12 */
                                fr12 = fr2;
                                /* 8c093bbc  jsr @r3; 8c093bbe  fmov fr15,fr4 */
                                fr4 = fr15;
                                sh4_set_r(14, r14); sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14);
                                a.r[0] = 0xfffffffeu;
                                a.fr[0] = fr4;
                                a.fr[1] = 0;
                                r0 = tc_call(0x8c09a458u, &a);
                                fr0 = u2f(r0);
                                r14 = sh4_r(14); fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
                                /* 8c093bc0  fadd fr0,fr13 */
                                fr13 = fr13 + fr0;
                                /* 8c093bc2  fdiv fr13,fr12 */
                                fr12 = fr12 / fr13;
                                /* 8c093bc4  bra 0x8c093c12; 8c093bc6  fmov fr12,fr4 */
                                fr4 = fr12;
                            } else {
                                /* 8c093b8e  cmp/eq #3,r0 */
                                /* 8c093b90  bt 0x8c093bc8 */
                                /* 8c093b92  cmp/eq #4,r0 */
                                /* 8c093b94  bt 0x8c093bc8 */
                                if (r0 == 0x3u || r0 == 0x4u) {
                                    /* 8c093bc8  mov.l @(0x8c093c74),r1 */
                                    /* 8c093bca  mov #-1,r4 */
                                    r4 = 0xffffffffu;
                                    /* 8c093bcc  mov.l @(0x8c093c70),r2 */
                                    /* 8c093bce  fmov.s @r1,fr2 */
                                    fr2 = rdf32(0x8c0a3864u);
                                    /* 8c093bd0  fmov.s @r2,fr3 */
                                    fr3 = rdf32(0x8c0a380cu);
                                    /* 8c093bd2  fadd fr15,fr2 */
                                    fr2 = fr2 + fr15;
                                    /* 8c093bd4  mov.l @(0x8c093c6c),r3 */
                                    /* 8c093bd6  fadd fr3,fr14 */
                                    fr14 = fr14 + fr3;
                                    /* 8c093bd8  fmov fr2,fr12 */
                                    fr12 = fr2;
                                    /* 8c093bda  jsr @r3; 8c093bdc  fmov fr15,fr4 */
                                    fr4 = fr15;
                                    sh4_set_r(14, r14); sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14);
                                    a.r[0] = 0xffffffffu;
                                    a.fr[0] = fr4;
                                    a.fr[1] = 0;
                                    r0 = tc_call(0x8c09a458u, &a);
                                    fr0 = u2f(r0);
                                    r14 = sh4_r(14); fr12 = sh4_fr(12); fr13 = sh4_fr(13); fr14 = sh4_fr(14);
                                    /* 8c093bde  fadd fr0,fr13 */
                                    fr13 = fr13 + fr0;
                                    /* 8c093be0  fdiv fr13,fr12 */
                                    fr12 = fr12 / fr13;
                                    /* 8c093be2  bra 0x8c093c12; 8c093be4  fmov fr12,fr4 */
                                    fr4 = fr12;
                                } else {
                                    /* 8c093b96  cmp/eq #5,r0 */
                                    /* 8c093b98  bt 0x8c093be6 */
                                    /* 8c093b9a  cmp/eq #6,r0 */
                                    /* 8c093b9c  bt 0x8c093be6 */
                                    if (r0 == 0x5u || r0 == 0x6u) {
                                        /* 8c093be6  mov.l @(0x8c093c7c),r1 */
                                        /* 8c093be8  mov.l @(0x8c093c80),r3 */
                                        /* 8c093bea  mov.l @(0x8c093c78),r2 */
                                        /* 8c093bec  fmov.s @r1,fr2 */
                                        fr2 = rdf32(0x8c0a3818u);
                                        /* 8c093bee  fmov.s @r3,fr0 */
                                        fr0 = rdf32(0x8c0a3814u);
                                        /* 8c093bf0  fmov fr15,fr1 */
                                        /* 8c093bf2  fadd fr2,fr1 */
                                        fr1 = fr15 + fr2;
                                        /* 8c093bf4  fmov.s @r2,fr3 */
                                        fr3 = rdf32(0x8c0a3810u);
                                        /* 8c093bf6  fmac fr0,fr15,fr13 */
                                        fr13 = sh4_fmac(fr0, fr15, fr13);
                                        /* 8c093bf8  fadd fr3,fr14 */
                                        fr14 = fr14 + fr3;
                                        /* 8c093bfa  fmov fr1,fr4 */
                                        fr4 = fr1;
                                        /* 8c093bfc  bra 0x8c093c12; 8c093bfe  fdiv fr13,fr4 */
                                        fr4 = fr4 / fr13;
                                    } else {
                                        /* 8c093b9e  cmp/eq #7,r0 */
                                        /* 8c093ba0  bt 0x8c093c00 */
                                        if (r0 != 0x7u) {
                                            /* 8c093ba2  bra 0x8c093c1a; 8c093ba4  nop */
                                            break;
                                        }
                                        /* 8c093c00  mov.l @(0x8c093c54),r1 */
                                        /* 8c093c02  fadd fr15,fr13 */
                                        fr13 = fr13 + fr15;
                                        /* 8c093c04  mov.l @(0x8c093c4c),r2 */
                                        /* 8c093c06  fmov.s @r1,fr2 */
                                        fr2 = rdf32(0x8c0a3860u);
                                        /* 8c093c08  fmov.s @r2,fr3 */
                                        fr3 = rdf32(0x8c0a3850u);
                                        /* 8c093c0a  fadd fr15,fr2 */
                                        fr2 = fr2 + fr15;
                                        /* 8c093c0c  fadd fr3,fr14 */
                                        fr14 = fr14 + fr3;
                                        /* 8c093c0e  fmov fr2,fr4 */
                                        /* 8c093c10  fdiv fr13,fr4 */
                                        fr4 = fr2 / fr13;
                                    }
                                }
                            }
                        }
                        /* 8c093c12  jsr @r14; 8c093c14  nop */
                        sh4_set_r(14, r14); sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14);
                        a.r[0] = r4;
                        a.fr[0] = fr4;
                        a.fr[1] = fr5;
                        r0 = tc_call(r14, &a);
                        fr0 = u2f(r0);
                        r13 = sh4_r(13); r14 = sh4_r(14); fr14 = sh4_fr(14);
                        /* 8c093c16  fmov fr14,fr5 */
                        /* 8c093c18  fadd fr0,fr5 */
                        fr5 = fr14 + fr0;
                    } while (0);
                    /* 8c093c1a  tst r13,r13 */
                    /* 8c093c1c  bt 0x8c093c20 */
                    if (r13 != 0) {
                        /* 8c093c1e  fneg fr5 */
                        fr5 = -fr5;
                    }
                } else {
                    /* 8c093b34  bra 0x8c093c20; 8c093b36  fmov fr4,fr5 */
                    fr5 = fr4;
                }
            } else {
                /* 8c093b20  mov.l @(0x8c093c44),r1 */
                r1 = 0x8c0a384cu;
                /* 8c093b22  tst r13,r13 */
                t = r13 == 0;
                /* 8c093b24  bf/s 0x8c093b2c; 8c093b26  fmov.s @r1,fr5 */
                fr5 = rdf32(r1);
                if (!t) {
                    /* 8c093b2c  bra 0x8c093c20; 8c093b2e  fneg fr5 */
                    fr5 = -fr5;
                } else {
                    /* 8c093b28  bra 0x8c093c20; 8c093b2a  nop */
                }
            }
        } else {
            /* 8c093b02  mov.l @(0x8c093c40),r2 */
            r2 = 0x8c0a3824u;
            /* 8c093b04  bra 0x8c093c20; 8c093b06  fmov.s @r2,fr5 */
            fr5 = rdf32(r2);
        }
        /* 8c093c20  fmov fr5,fr0 */
        fr0 = fr5;
    } while (0);
    /* 8c093c22  add #12,r15 */
    r15 += 12u;
    /* 8c093c24  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c093c26  fmov.s @r15+,fr12 */
    fr12 = rdf32(r15);
    r15 += 4u;
    /* 8c093c28  fmov.s @r15+,fr13 */
    fr13 = rdf32(r15);
    r15 += 4u;
    /* 8c093c2a  fmov.s @r15+,fr14 */
    fr14 = rdf32(r15);
    r15 += 4u;
    /* 8c093c2c  fmov.s @r15+,fr15 */
    fr15 = rdf32(r15);
    r15 += 4u;
    /* 8c093c2e  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c093c30  rts; 8c093c32  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13); sh4_set_r(14, r14); sh4_set_fr(12, fr12); sh4_set_fr(13, fr13); sh4_set_fr(14, fr14); sh4_set_fr(15, fr15);
    return fr0;
}
