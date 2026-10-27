#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c082954(f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r14 = 0, r15 = 0, t = 0, pr = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r14 = sh4_r(14);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r10; (void)r11; (void)r12; (void)r13; (void)r14; (void)r15; (void)t; (void)pr; (void)fr0; (void)fr1; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c082954  mov.l r14,@-r15 */
    r15 -= 4u;
    wr32(r15, r14);
    /* 8c082956  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c082958  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c08295a  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c08295c  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c08295e  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c082960  add #-12,r15 */
    r15 -= 12u;
    /* 8c082962  mov #8,r0 */
    r0 = 0x8u;
    /* 8c082964  fmov fr4,fr5 */
    fr5 = fr4;
    /* 8c082966  mov #0,r6 */
    r6 = 0x0u;
    /* 8c082968  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c08296a  mov.l @(8,r15),r3 */
    r3 = rd32(r15 + 8u);
    /* 8c08296c  mov r6,r4 */
    r4 = 0x0u;
    /* 8c08296e  cmp/pz r3 */
    t = (s32)r3 >= 0;
    /* 8c082970  bt/s 0x8c082976; 8c082972  mov #8,r5 */
    r5 = 0x8u;
    if (!t) {
        /* 8c082974  mov r5,r4 */
        r4 = r5;
    }
    /* 8c082976  fldi0 fr3 */
    /* 8c082978  fcmp/eq fr3,fr5 */
    t = fr5 == (0.0f);
    /* 8c08297a  mov #1,r10 */
    r10 = 0x1u;
    /* 8c08297c  bf/s 0x8c082984; 8c08297e  mov #4,r13 */
    r13 = 0x4u;
    if (!t) {
        /* 8c082984  mov.l @(8,r15),r2 */
        /* 8c082986  mov.l @(0x8c082b44),r3 */
        /* 8c082988  mov.l @(0x8c082b48),r1 */
        /* 8c08298a  and r3,r2 */
        r2 = rd32(r15 + 8u) & 0x7fffffffu;
        /* 8c08298c  cmp/eq r1,r2 */
        /* 8c08298e  bf 0x8c082996 */
        if (r2 != 0x7f800000u) {
            /* 8c082996  fcmp/eq fr5,fr5 */
            /* 8c082998  bt 0x8c08299c */
            if (fr5 != fr5) {
                /* 8c08299a  or r10,r4 */
                r4 |= r10;
            }
        } else {
            /* 8c082990  mov #2,r0 */
            r0 = 0x2u;
            /* 8c082992  bra 0x8c08299c; 8c082994  or r0,r4 */
            r4 |= r0;
        }
    } else {
        /* 8c082980  bra 0x8c08299c; 8c082982  or r13,r4 */
        r4 |= r13;
    }
    /* 8c08299c  mov r4,r2 */
    /* 8c08299e  mov #3,r14 */
    r14 = 0x3u;
    /* 8c0829a0  tst r14,r2 */
    t = (r4 & 0x3u) == 0;
    /* 8c0829a2  bt/s 0x8c0829ae; 8c0829a4  mov r4,r12 */
    r12 = r4;
    if (t) {
        /* 8c0829ae  tst r12,r5 */
        /* 8c0829b0  bt 0x8c0829b8 */
        if ((r5 & r12) == 0) {
            /* 8c0829b8  mov r6,r12 */
            r12 = r6;
        } else {
            /* 8c0829b2  fneg fr4 */
            fr4 = -fr4;
            /* 8c0829b4  bra 0x8c0829ba; 8c0829b6  mov r10,r12 */
            r12 = r10;
        }
        /* 8c0829ba  mov.l @(0x8c082b50),r2 */
        r2 = 0x8c0a3850u;
        /* 8c0829bc  mov r15,r4 */
        /* 8c0829be  mov.l @(0x8c082b54),r3 */
        /* 8c0829c0  add #4,r4 */
        r4 = r15 + 4u;
        /* 8c0829c2  jsr @r3; 8c0829c4  fmov.s @r2,fr5 */
        fr5 = rdf32(r2);
        sh4_set_r(10, r10); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14);
        a.r[0] = r4;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        r0 = tc_call(0x8c093c84u, &a);
        fr0 = u2f(r0);
        r10 = sh4_r(10); r12 = sh4_r(12); r13 = sh4_r(13); r14 = sh4_r(14);
        /* 8c0829c6  mov r15,r2 */
        /* 8c0829c8  mov.l @(0x8c082b48),r1 */
        /* 8c0829ca  fmov.s fr0,@r15 */
        wrf32(r15, fr0);
        /* 8c0829cc  mov.l @(4,r15),r3 */
        /* 8c0829ce  and r14,r3 */
        /* 8c0829d0  mov.l r3,@(4,r15) */
        wr32(r15 + 4u, (rd32(r15 + 4u) & r14));
        /* 8c0829d2  mov.l @r2,r0 */
        /* 8c0829d4  mov #-23,r2 */
        /* 8c0829d6  and r1,r0 */
        r0 = rd32(r15) & 0x7f800000u;
        /* 8c0829d8  shad r2,r0 */
        r0 = (0x80000000u) == 0 ? r0 << (0x9u) : (0x9u) == 0 ? (u32)((s32)r0 >> 31) : (u32)((s32)r0 >> (32u - (0x9u)));
        /* 8c0829da  mov #-127,r2 */
        /* 8c0829dc  add #-127,r0 */
        r0 -= 127u;
        /* 8c0829de  cmp/gt r2,r0 */
        /* 8c0829e0  bt 0x8c082a10 */
        if ((s32)r0 > (s32)0xffffff81u) {
            /* 8c082a10  fmov.s @r15,fr3 */
            fr3 = rdf32(r15);
            /* 8c082a12  mov.l @(0x8c082b50),r3 */
            /* 8c082a14  fmov fr3,fr1 */
            /* 8c082a16  fmul fr3,fr1 */
            fr1 = fr3 * fr3;
            /* 8c082a18  mov.l @(0x8c082b64),r7 */
            r7 = 0x8c0a292cu;
            /* 8c082a1a  mov.l @(4,r15),r0 */
            r0 = rd32(r15 + 4u);
            /* 8c082a1c  mov.l @(0x8c082b68),r6 */
            r6 = 0x8c0a291cu;
            /* 8c082a1e  mov r7,r5 */
            r5 = 0x8c0a292cu;
            /* 8c082a20  fmov.s @r3,fr4 */
            fr4 = rdf32(0x8c0a3850u);
            /* 8c082a22  cmp/eq #0,r0 */
            t = r0 == 0x0u;
            /* 8c082a24  mov r6,r11 */
            r11 = 0x8c0a291cu;
            /* 8c082a26  bt/s 0x8c082a3a; 8c082a28  fsub fr3,fr4 */
            fr4 = fr4 - fr3;
            if (t) {
                /* 8c082a3a  mov r11,r6 */
                /* 8c082a3c  fmov.s @r6+,fr4 */
                fr4 = rdf32(r11);
                r6 = r11 + 4u;
                /* 8c082a3e  mov r14,r4 */
                r4 = r14;
                do {
                    /* 8c082a40  fmov.s @r6+,fr3 */
                    fr3 = rdf32(r6);
                    r6 += 4u;
                    /* 8c082a42  add #-1,r4 */
                    r4 -= 1u;
                    /* 8c082a44  fmov fr1,fr0 */
                    fr0 = fr1;
                    /* 8c082a46  cmp/pl r4 */
                    t = (s32)r4 > 0;
                    /* 8c082a48  fmac fr0,fr4,fr3 */
                    fr3 = sh4_fmac(fr0, fr4, fr3);
                    /* 8c082a4a  bt/s 0x8c082a40; 8c082a4c  fmov fr3,fr4 */
                    fr4 = fr3;
                } while (t);
                /* 8c082a4e  fmov fr4,fr6 */
                fr6 = fr4;
                /* 8c082a50  mov r13,r4 */
                r4 = r13;
                /* 8c082a52  fmov.s @r5+,fr4 */
                fr4 = rdf32(r5);
                r5 += 4u;
                do {
                    /* 8c082a54  fmov.s @r5+,fr3 */
                    fr3 = rdf32(r5);
                    r5 += 4u;
                    /* 8c082a56  add #-1,r4 */
                    r4 -= 1u;
                    /* 8c082a58  fmov fr1,fr0 */
                    fr0 = fr1;
                    /* 8c082a5a  cmp/pl r4 */
                    t = (s32)r4 > 0;
                    /* 8c082a5c  fmac fr0,fr4,fr3 */
                    fr3 = sh4_fmac(fr0, fr4, fr3);
                    /* 8c082a5e  bt/s 0x8c082a54; 8c082a60  fmov fr3,fr4 */
                    fr4 = fr3;
                } while (t);
                /* 8c082a62  fmov.s @r15,fr3 */
                fr3 = rdf32(r15);
                /* 8c082a64  fmov fr4,fr5 */
                fr5 = fr4;
                /* 8c082a66  fmul fr6,fr3 */
                /* 8c082a68  fmov fr3,fr4 */
                fr4 = (fr3 * fr6);
                /* 8c082a6a  bra 0x8c082b2a; 8c082a6c  fdiv fr5,fr4 */
                fr4 = fr4 / fr5;
            } else {
                /* 8c082a2a  cmp/eq #1,r0 */
                /* 8c082a2c  bt 0x8c082a6e */
                if (r0 == 0x1u) {
                    /* 8c082a6e  fmov fr4,fr3 */
                    /* 8c082a70  mov r7,r5 */
                    /* 8c082a72  fmov fr4,fr5 */
                    /* 8c082a74  fmul fr3,fr5 */
                    fr5 = fr4 * fr4;
                    /* 8c082a76  fmov.s fr4,@r15 */
                    wrf32(r15, fr4);
                    /* 8c082a78  mov r13,r4 */
                    r4 = r13;
                    /* 8c082a7a  fmov.s @r5+,fr4 */
                    fr4 = rdf32(r7);
                    r5 = r7 + 4u;
                    do {
                        /* 8c082a7c  fmov.s @r5+,fr3 */
                        fr3 = rdf32(r5);
                        r5 += 4u;
                        /* 8c082a7e  add #-1,r4 */
                        r4 -= 1u;
                        /* 8c082a80  fmov fr5,fr0 */
                        fr0 = fr5;
                        /* 8c082a82  cmp/pl r4 */
                        t = (s32)r4 > 0;
                        /* 8c082a84  fmac fr0,fr4,fr3 */
                        fr3 = sh4_fmac(fr0, fr4, fr3);
                        /* 8c082a86  bt/s 0x8c082a7c; 8c082a88  fmov fr3,fr4 */
                        fr4 = fr3;
                    } while (t);
                    /* 8c082a8a  fmov.s @r15,fr3 */
                    fr3 = rdf32(r15);
                    /* 8c082a8c  mov r6,r5 */
                    /* 8c082a8e  fmov fr4,fr6 */
                    fr6 = fr4;
                    /* 8c082a90  mov r14,r4 */
                    r4 = r14;
                    /* 8c082a92  fmov fr3,fr5 */
                    /* 8c082a94  fmul fr3,fr5 */
                    fr5 = fr3 * fr3;
                    /* 8c082a96  fmov.s @r5+,fr4 */
                    fr4 = rdf32(r6);
                    r5 = r6 + 4u;
                    do {
                        /* 8c082a98  fmov.s @r5+,fr3 */
                        fr3 = rdf32(r5);
                        r5 += 4u;
                        /* 8c082a9a  add #-1,r4 */
                        r4 -= 1u;
                        /* 8c082a9c  fmov fr5,fr0 */
                        fr0 = fr5;
                        /* 8c082a9e  cmp/pl r4 */
                        t = (s32)r4 > 0;
                        /* 8c082aa0  fmac fr0,fr4,fr3 */
                        fr3 = sh4_fmac(fr0, fr4, fr3);
                        /* 8c082aa2  bt/s 0x8c082a98; 8c082aa4  fmov fr3,fr4 */
                        fr4 = fr3;
                    } while (t);
                    /* 8c082aa6  fmov.s @r15,fr3 */
                    /* 8c082aa8  fmov fr4,fr5 */
                    /* 8c082aaa  fmul fr5,fr3 */
                    fr3 = rdf32(r15) * fr4;
                    /* 8c082aac  fmov fr6,fr4 */
                    fr4 = fr6;
                    /* 8c082aae  bra 0x8c082b2a; 8c082ab0  fdiv fr3,fr4 */
                    fr4 = fr4 / fr3;
                } else {
                    /* 8c082a2e  cmp/eq #2,r0 */
                    /* 8c082a30  bt 0x8c082ab2 */
                    if (r0 == 0x2u) {
                        /* 8c082ab2  fmov.s @r5+,fr4 */
                        fr4 = rdf32(r5);
                        r5 += 4u;
                        /* 8c082ab4  mov r13,r4 */
                        r4 = r13;
                        do {
                            /* 8c082ab6  fmov.s @r5+,fr3 */
                            fr3 = rdf32(r5);
                            r5 += 4u;
                            /* 8c082ab8  add #-1,r4 */
                            r4 -= 1u;
                            /* 8c082aba  fmov fr1,fr0 */
                            fr0 = fr1;
                            /* 8c082abc  cmp/pl r4 */
                            t = (s32)r4 > 0;
                            /* 8c082abe  fmac fr0,fr4,fr3 */
                            fr3 = sh4_fmac(fr0, fr4, fr3);
                            /* 8c082ac0  bt/s 0x8c082ab6; 8c082ac2  fmov fr3,fr4 */
                            fr4 = fr3;
                        } while (t);
                        /* 8c082ac4  mov r11,r5 */
                        /* 8c082ac6  fmov fr4,fr6 */
                        fr6 = fr4;
                        /* 8c082ac8  fmov.s @r5+,fr4 */
                        fr4 = rdf32(r11);
                        r5 = r11 + 4u;
                        /* 8c082aca  mov r14,r4 */
                        r4 = r14;
                        do {
                            /* 8c082acc  fmov.s @r5+,fr3 */
                            fr3 = rdf32(r5);
                            r5 += 4u;
                            /* 8c082ace  add #-1,r4 */
                            r4 -= 1u;
                            /* 8c082ad0  fmov fr1,fr0 */
                            fr0 = fr1;
                            /* 8c082ad2  cmp/pl r4 */
                            t = (s32)r4 > 0;
                            /* 8c082ad4  fmac fr0,fr4,fr3 */
                            fr3 = sh4_fmac(fr0, fr4, fr3);
                            /* 8c082ad6  bt/s 0x8c082acc; 8c082ad8  fmov fr3,fr4 */
                            fr4 = fr3;
                        } while (t);
                        /* 8c082ada  fmov.s @r15,fr3 */
                        /* 8c082adc  fmov fr4,fr5 */
                        /* 8c082ade  fmul fr5,fr3 */
                        fr3 = rdf32(r15) * fr4;
                        /* 8c082ae0  fmov fr6,fr4 */
                        fr4 = fr6;
                        /* 8c082ae2  bra 0x8c082b28; 8c082ae4  fdiv fr3,fr4 */
                        fr4 = fr4 / fr3;
                        /* 8c082b28  add #1,r12 */
                        r12 += 1u;
                    } else {
                        /* 8c082a32  cmp/eq #3,r0 */
                        /* 8c082a34  bt 0x8c082ae6 */
                        if (r0 == 0x3u) {
                            /* 8c082ae6  fmov fr4,fr3 */
                            /* 8c082ae8  mov r6,r5 */
                            /* 8c082aea  fmov fr4,fr5 */
                            /* 8c082aec  fmul fr3,fr5 */
                            fr5 = fr4 * fr4;
                            /* 8c082aee  fmov.s fr4,@r15 */
                            wrf32(r15, fr4);
                            /* 8c082af0  mov r14,r4 */
                            r4 = r14;
                            /* 8c082af2  fmov.s @r5+,fr4 */
                            fr4 = rdf32(r6);
                            r5 = r6 + 4u;
                            do {
                                /* 8c082af4  fmov.s @r5+,fr3 */
                                fr3 = rdf32(r5);
                                r5 += 4u;
                                /* 8c082af6  add #-1,r4 */
                                r4 -= 1u;
                                /* 8c082af8  fmov fr5,fr0 */
                                fr0 = fr5;
                                /* 8c082afa  cmp/pl r4 */
                                t = (s32)r4 > 0;
                                /* 8c082afc  fmac fr0,fr4,fr3 */
                                fr3 = sh4_fmac(fr0, fr4, fr3);
                                /* 8c082afe  bt/s 0x8c082af4; 8c082b00  fmov fr3,fr4 */
                                fr4 = fr3;
                            } while (t);
                            /* 8c082b02  fmov.s @r15,fr3 */
                            fr3 = rdf32(r15);
                            /* 8c082b04  mov r7,r5 */
                            /* 8c082b06  fmov fr4,fr6 */
                            fr6 = fr4;
                            /* 8c082b08  mov r13,r4 */
                            r4 = r13;
                            /* 8c082b0a  fmov fr3,fr5 */
                            /* 8c082b0c  fmul fr3,fr5 */
                            fr5 = fr3 * fr3;
                            /* 8c082b0e  fmov.s @r5+,fr4 */
                            fr4 = rdf32(r7);
                            r5 = r7 + 4u;
                            do {
                                /* 8c082b10  fmov.s @r5+,fr3 */
                                fr3 = rdf32(r5);
                                r5 += 4u;
                                /* 8c082b12  add #-1,r4 */
                                r4 -= 1u;
                                /* 8c082b14  fmov fr5,fr0 */
                                fr0 = fr5;
                                /* 8c082b16  cmp/pl r4 */
                                t = (s32)r4 > 0;
                                /* 8c082b18  fmac fr0,fr4,fr3 */
                                fr3 = sh4_fmac(fr0, fr4, fr3);
                                /* 8c082b1a  bt/s 0x8c082b10; 8c082b1c  fmov fr3,fr4 */
                                fr4 = fr3;
                            } while (t);
                            /* 8c082b1e  fmov.s @r15,fr3 */
                            /* 8c082b20  fmov fr4,fr5 */
                            /* 8c082b22  fmul fr6,fr3 */
                            /* 8c082b24  fmov fr3,fr4 */
                            /* 8c082b26  fdiv fr5,fr4 */
                            fr4 = ((rdf32(r15) * fr6)) / fr4;
                            /* 8c082b28  add #1,r12 */
                            r12 += 1u;
                        } else {
                            /* 8c082a36  bra 0x8c082b2a; 8c082a38  nop */
                        }
                    }
                }
            }
        } else {
            /* 8c0829e2  mov.l @(4,r15),r0 */
            r0 = rd32(r15 + 4u);
            /* 8c0829e4  cmp/eq #0,r0 */
            /* 8c0829e6  bt 0x8c0829f8 */
            if (r0 == 0x0u) {
                /* 8c0829f8  mov.l @(0x8c082b58),r3 */
                r3 = 0x8c0a3828u;
                /* 8c0829fa  bra 0x8c082b2a; 8c0829fc  fmov.s @r3,fr4 */
                fr4 = rdf32(r3);
            } else {
                /* 8c0829e8  cmp/eq #1,r0 */
                /* 8c0829ea  bt 0x8c0829fe */
                if (r0 == 0x1u) {
                    /* 8c0829fe  mov.l @(0x8c082b5c),r0 */
                    r0 = 0x8c0a3830u;
                    /* 8c082a00  bra 0x8c082a0c; 8c082a02  nop */
                    /* 8c082a0c  bra 0x8c082b2a; 8c082a0e  fmov.s @r0,fr4 */
                    fr4 = rdf32(r0);
                } else {
                    /* 8c0829ec  cmp/eq #2,r0 */
                    /* 8c0829ee  bt 0x8c082a04 */
                    if (r0 == 0x2u) {
                        /* 8c082a04  mov.l @(0x8c082b4c),r1 */
                        r1 = 0x8c0a3824u;
                        /* 8c082a06  bra 0x8c082b2a; 8c082a08  fmov.s @r1,fr4 */
                        fr4 = rdf32(r1);
                    } else {
                        /* 8c0829f0  cmp/eq #3,r0 */
                        /* 8c0829f2  bt 0x8c082a0a */
                        if (r0 == 0x3u) {
                            /* 8c082a0a  mov.l @(0x8c082b60),r0 */
                            r0 = 0x8c0a3858u;
                            /* 8c082a0c  bra 0x8c082b2a; 8c082a0e  fmov.s @r0,fr4 */
                            fr4 = rdf32(r0);
                        } else {
                            /* 8c0829f4  bra 0x8c082b2a; 8c0829f6  nop */
                        }
                    }
                }
            }
        }
        /* 8c082b2a  tst r10,r12 */
        /* 8c082b2c  bt 0x8c082b30 */
        if ((r12 & r10) != 0) {
            /* 8c082b2e  fneg fr4 */
            fr4 = -fr4;
        }
        /* 8c082b30  fmov fr4,fr0 */
        fr0 = fr4;
    } else {
        /* 8c0829a6  mov.l @(0x8c082b4c),r1 */
        /* 8c0829a8  fmov.s @r1,fr0 */
        fr0 = rdf32(0x8c0a3824u);
        /* 8c0829aa  bra 0x8c082b32; 8c0829ac  nop */
    }
    /* 8c082b32  add #12,r15 */
    r15 += 12u;
    /* 8c082b34  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c082b36  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c082b38  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c082b3a  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c082b3c  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    /* 8c082b3e  rts; 8c082b40  mov.l @r15+,r14 */
    r14 = rd32(r15);
    r15 += 4u;
    sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13); sh4_set_r(14, r14);
    return fr0;
}
