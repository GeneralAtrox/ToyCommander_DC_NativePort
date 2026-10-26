#include "tc_rt.h"

/* The bits of a float as an integer and back (the SH-4's FPUL and register moves, fabs). */
static f32 u2f(u32 x) { union { u32 u; f32 f; } v; v.u = x; return v.f; }

f32 fn_8c0499b0(u32 param_r4, s32 param_r5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r12 = 0, r15 = 0, pr = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r12 = sh4_r(12);
    r15 = 0x8cffe000u;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r12; (void)r15; (void)pr; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c0499b0  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c0499b2  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c0499b4  add #-52,r15 */
    r15 -= 52u;
    /* 8c0499b6  mov r4,r6 */
    r6 = r4;
    /* 8c0499b8  mov.l r4,@(8,r15) */
    wr32(r15 + 8u, r4);
    /* 8c0499ba  mov r5,r4 */
    /* 8c0499bc  add #40,r4 */
    r4 = r5 + 40u;
    /* 8c0499be  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c0499c0  mov r15,r7 */
    /* 8c0499c2  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c0499c4  mov r5,r12 */
    r12 = r5;
    /* 8c0499c6  fmov.s @r6+,fr6 */
    fr6 = rdf32(r6);
    r6 += 4u;
    /* 8c0499c8  add #40,r7 */
    r7 = r15 + 40u;
    /* 8c0499ca  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c0499cc  fsub fr7,fr9 */
    fr9 = fr9 - fr7;
    /* 8c0499ce  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c0499d0  mov r7,r5 */
    /* 8c0499d2  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c0499d4  fsub fr6,fr8 */
    fr8 = fr8 - fr6;
    /* 8c0499d6  add #8,r5 */
    r5 = r7 + 8u;
    /* 8c0499d8  mov.l @(0x8c049b2c),r2 */
    /* 8c0499da  fsub fr4,fr5 */
    fr5 = fr5 - fr4;
    /* 8c0499dc  mov r15,r4 */
    r4 = r15;
    /* 8c0499de  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c0499e0  fmov.s fr8,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr8);
    /* 8c0499e2  fmov.s fr9,@r7 */
    wrf32(r7, fr9);
    /* 8c0499e4  jsr @r2; 8c0499e6  add #40,r4 */
    r4 += 40u;
    sh4_set_r(12, r12);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = 0;
    a.r[3] = r7;
    r0 = tc_call(0x8c0612e4u, &a);
    fr0 = u2f(r0);
    r12 = sh4_r(12);
    /* 8c0499e8  mov #4,r0 */
    r0 = 0x4u;
    /* 8c0499ea  fmov.s fr0,@(r0,r15) */
    wrf32(r0 + r15, fr0);
    /* 8c0499ec  mova @(0x8c049b30),r0 */
    r0 = 0x8c049b30u;
    /* 8c0499ee  fmov.s @r0,fr3 */
    /* 8c0499f0  fcmp/gt fr0,fr3 */
    /* 8c0499f2  bf 0x8c0499fe */
    if (!(rdf32(0x8c049b30u) > fr0)) {
        /* 8c0499fe  mov r12,r7 */
        /* 8c049a00  add #76,r7 */
        r7 = r12 + 76u;
        /* 8c049a02  mov.b @r7,r2 */
        /* 8c049a04  tst r2,r2 */
        /* 8c049a06  bf 0x8c049a10 */
        do {
            if ((u32)(s32)(s8)rd8(r7) != 0) {
                /* 8c049a10  mov.b @r7,r0 */
                /* 8c049a12  extu.b r0,r0 */
                r0 = (u32)(s32)(s8)rd8(r7) & 0xffu;
                /* 8c049a14  cmp/eq #1,r0 */
                /* 8c049a16  bf 0x8c049ae4 */
                if (r0 != 0x1u) break;
                /* 8c049a18  mov r7,r6 */
                /* 8c049a1a  add #4,r6 */
                r6 = r7 + 4u;
            } else {
                /* 8c049a08  mov r7,r4 */
                /* 8c049a0a  add #4,r4 */
                r4 = r7 + 4u;
                /* 8c049a0c  bra 0x8c049a1c; 8c049a0e  mov r4,r6 */
                r6 = r4;
            }
            /* 8c049a1c  mov #4,r0 */
            /* 8c049a1e  mov r15,r4 */
            /* 8c049a20  fmov.s @(r0,r15),fr3 */
            fr3 = rdf32(r15 + 0x4u);
            /* 8c049a22  add #40,r4 */
            r4 = r15 + 40u;
            /* 8c049a24  mov r15,r1 */
            /* 8c049a26  mov r15,r3 */
            /* 8c049a28  fsrra fr3 */
            fr3 = sh4_fsrra(fr3);
            /* 8c049a2a  add #40,r1 */
            r1 = r15 + 40u;
            /* 8c049a2c  add #28,r3 */
            r3 = r15 + 28u;
            /* 8c049a2e  mov r1,r5 */
            /* 8c049a30  add #8,r5 */
            r5 = r1 + 8u;
            /* 8c049a32  fmov.s fr3,@r15 */
            wrf32(r15, fr3);
            /* 8c049a34  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c049a36  fmul fr3,fr5 */
            fr5 = fr5 * fr3;
            /* 8c049a38  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c049a3a  fmov.s @r4,fr4 */
            fr4 = rdf32(r4);
            /* 8c049a3c  fmul fr3,fr6 */
            fr6 = fr6 * fr3;
            /* 8c049a3e  fmul fr3,fr4 */
            fr4 = fr4 * fr3;
            /* 8c049a40  fmov.s fr4,@r5 */
            wrf32(r5, fr4);
            /* 8c049a42  fmov.s fr6,@-r5 */
            r5 -= 4u;
            wrf32(r5, fr6);
            /* 8c049a44  fmov.s fr5,@r1 */
            wrf32(r1, fr5);
            /* 8c049a46  mov.l @(8,r15),r2 */
            r2 = rd32(r15 + 8u);
            /* 8c049a48  mov.l @(4,r2),r0 */
            r0 = rd32(r2 + 4u);
            /* 8c049a4a  mov.l @r2,r1 */
            /* 8c049a4c  mov.l r1,@r3 */
            wr32(r3, rd32(r2));
            /* 8c049a4e  mov.l r0,@(4,r3) */
            wr32(r3 + 4u, r0);
            /* 8c049a50  mova @(0x8c049b34),r0 */
            /* 8c049a52  mov.l @(8,r2),r1 */
            /* 8c049a54  mov.l r1,@(8,r3) */
            wr32(r3 + 8u, rd32(r2 + 8u));
            /* 8c049a56  fmov.s @r0,fr3 */
            fr3 = rdf32(0x8c049b34u);
            /* 8c049a58  mov #12,r0 */
            /* 8c049a5a  fmov.s @(r0,r6),fr2 */
            fr2 = rdf32(r6 + 0xcu);
            /* 8c049a5c  mov r15,r6 */
            /* 8c049a5e  mov r15,r5 */
            /* 8c049a60  add #28,r6 */
            r6 = r15 + 28u;
            /* 8c049a62  fmul fr3,fr2 */
            fr2 = fr2 * fr3;
            /* 8c049a64  mov r6,r4 */
            /* 8c049a66  add #40,r5 */
            r5 = r15 + 40u;
            /* 8c049a68  fmov.s @r5+,fr9 */
            fr9 = rdf32(r5);
            r5 += 4u;
            /* 8c049a6a  fmov.s @r4+,fr7 */
            fr7 = rdf32(r6);
            r4 = r6 + 4u;
            /* 8c049a6c  fmov.s @r5+,fr8 */
            fr8 = rdf32(r5);
            r5 += 4u;
            /* 8c049a6e  fmov.s @r4+,fr6 */
            fr6 = rdf32(r4);
            r4 += 4u;
            /* 8c049a70  fmov fr2,fr10 */
            /* 8c049a72  fneg fr10 */
            /* 8c049a74  fmov fr10,fr0 */
            fr0 = (-fr2);
            /* 8c049a76  fmac fr0,fr9,fr7 */
            fr7 = sh4_fmac(fr0, fr9, fr7);
            /* 8c049a78  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c049a7a  fmac fr0,fr8,fr6 */
            fr6 = sh4_fmac(fr0, fr8, fr6);
            /* 8c049a7c  fmov.s @r4,fr5 */
            fr5 = rdf32(r4);
            /* 8c049a7e  mov r12,r5 */
            /* 8c049a80  add #12,r5 */
            r5 = r12 + 12u;
            /* 8c049a82  fmac fr0,fr4,fr5 */
            fr5 = sh4_fmac(fr0, fr4, fr5);
            /* 8c049a84  fmov.s fr5,@r4 */
            wrf32(r4, fr5);
            /* 8c049a86  fmov.s fr6,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr6);
            /* 8c049a88  fmov.s fr7,@r6 */
            wrf32(r6, fr7);
            /* 8c049a8a  mov r15,r6 */
            /* 8c049a8c  add #28,r6 */
            r6 = r15 + 28u;
            /* 8c049a8e  fmov.s @r5+,fr8 */
            fr8 = rdf32(r5);
            r5 += 4u;
            /* 8c049a90  mov r6,r4 */
            /* 8c049a92  fmov.s @r4+,fr6 */
            fr6 = rdf32(r6);
            r4 = r6 + 4u;
            /* 8c049a94  fmov.s @r5+,fr9 */
            fr9 = rdf32(r5);
            r5 += 4u;
            /* 8c049a96  fmov.s @r4+,fr7 */
            fr7 = rdf32(r4);
            r4 += 4u;
            /* 8c049a98  fmov.s @r5,fr4 */
            /* 8c049a9a  fmov.s @r4,fr5 */
            /* 8c049a9c  fsub fr4,fr5 */
            fr5 = rdf32(r4) - rdf32(r5);
            /* 8c049a9e  mov.l @(0x8c049b38),r2 */
            /* 8c049aa0  fsub fr8,fr6 */
            fr6 = fr6 - fr8;
            /* 8c049aa2  mov r15,r5 */
            /* 8c049aa4  fsub fr9,fr7 */
            fr7 = fr7 - fr9;
            /* 8c049aa6  add #28,r5 */
            r5 = r15 + 28u;
            /* 8c049aa8  fmov.s fr5,@r4 */
            wrf32(r4, fr5);
            /* 8c049aaa  fmov.s fr7,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr7);
            /* 8c049aac  mov r15,r4 */
            r4 = r15;
            /* 8c049aae  fmov.s fr6,@r6 */
            wrf32(r6, fr6);
            /* 8c049ab0  mov r15,r6 */
            /* 8c049ab2  add #40,r6 */
            r6 = r15 + 40u;
            /* 8c049ab4  jsr @r2; 8c049ab6  add #16,r4 */
            r4 += 16u;
            a.r[0] = r4;
            a.r[1] = r5;
            a.r[2] = r6;
            a.r[3] = r7;
            r0 = tc_call(0x8c05dd10u, &a);
            fr0 = u2f(r0);
            r12 = sh4_r(12);
            /* 8c049ab8  mov r15,r6 */
            /* 8c049aba  add #16,r6 */
            r6 = r15 + 16u;
            /* 8c049abc  mov r12,r5 */
            /* 8c049abe  mov r6,r4 */
            /* 8c049ac0  add #12,r5 */
            r5 = r12 + 12u;
            /* 8c049ac2  fmov.s @r4+,fr7 */
            fr7 = rdf32(r6);
            r4 = r6 + 4u;
            /* 8c049ac4  fmov.s @r5+,fr8 */
            fr8 = rdf32(r5);
            r5 += 4u;
            /* 8c049ac6  fmov.s @r4+,fr5 */
            fr5 = rdf32(r4);
            r4 += 4u;
            /* 8c049ac8  fmov.s @r5+,fr9 */
            fr9 = rdf32(r5);
            r5 += 4u;
            /* 8c049aca  fadd fr8,fr7 */
            fr7 = fr7 + fr8;
            /* 8c049acc  mov.l @(0x8c049b3c),r3 */
            /* 8c049ace  fmov.s @r5,fr4 */
            fr4 = rdf32(r5);
            /* 8c049ad0  fadd fr9,fr5 */
            fr5 = fr5 + fr9;
            /* 8c049ad2  fmov.s @r4,fr6 */
            fr6 = rdf32(r4);
            /* 8c049ad4  fmov fr0,fr10 */
            fr10 = fr0;
            /* 8c049ad6  fadd fr4,fr6 */
            fr6 = fr6 + fr4;
            /* 8c049ad8  fmov.s fr6,@r4 */
            wrf32(r4, fr6);
            /* 8c049ada  fmov.s fr5,@-r4 */
            r4 -= 4u;
            wrf32(r4, fr5);
            /* 8c049adc  fmov.s fr7,@r6 */
            wrf32(r6, fr7);
            /* 8c049ade  fmov.s @r3,fr3 */
            /* 8c049ae0  fcmp/eq fr3,fr10 */
            /* 8c049ae2  bf 0x8c049aee */
            if (fr10 != rdf32(0x8c0a0ee4u)) {
                /* 8c049aee  mov.l @(0x8c049b40),r3 */
                /* 8c049af0  mov r15,r5 */
                /* 8c049af2  mov r12,r4 */
                r4 = r12;
                /* 8c049af4  add #16,r5 */
                r5 = r15 + 16u;
                /* 8c049af6  jsr @r3; 8c049af8  add #40,r4 */
                r4 += 40u;
                a.r[0] = r4;
                a.r[1] = r5;
                a.r[2] = r6;
                a.r[3] = 0;
                r0 = tc_call(0x8c061378u, &a);
                fr0 = u2f(r0);
                /* 8c049afa  fsrra fr0 */
                fr0 = sh4_fsrra(fr0);
                /* 8c049afc  mov #12,r0 */
                r0 = 0xcu;
                /* 8c049afe  fldi1 fr5 */
                fr5 = 1.0f;
                /* 8c049b00  fmov fr5,fr4 */
                fr4 = fr5;
                /* 8c049b02  fmov.s fr0,@(r0,r15) */
                wrf32(r0 + r15, fr0);
                /* 8c049b04  mov #4,r0 */
                r0 = 0x4u;
                /* 8c049b06  fmov.s @(r0,r15),fr2 */
                /* 8c049b08  fmov.s @r15,fr3 */
                /* 8c049b0a  fmov fr0,fr1 */
                /* 8c049b0c  fmul fr3,fr2 */
                /* 8c049b0e  fmul fr1,fr2 */
                /* 8c049b10  fsub fr2,fr4 */
                fr4 = fr4 - ((rdf32(r15 + 0x4u) * rdf32(r15)) * fr0);
                /* 8c049b12  fcmp/gt fr5,fr4 */
                /* 8c049b14  bf 0x8c049b1a */
                if (!(fr4 > fr5)) {
                    /* 8c049b1a  fldi0 fr2 */
                    fr2 = 0.0f;
                    /* 8c049b1c  fcmp/gt fr4,fr2 */
                    /* 8c049b1e  bf 0x8c049b22 */
                    if (fr2 > fr4) {
                        /* 8c049b20  fmov fr2,fr4 */
                        fr4 = fr2;
                    }
                } else {
                    /* 8c049b16  bra 0x8c049b22; 8c049b18  fmov fr5,fr4 */
                    fr4 = fr5;
                }
                /* 8c049b22  fmov fr4,fr0 */
                fr0 = fr4;
                /* 8c049b24  add #52,r15 */
                r15 += 52u;
                /* 8c049b26  lds.l @r15+,pr */
                pr = rd32(r15); r15 += 4u;
                /* 8c049b28  rts; 8c049b2a  mov.l @r15+,r12 */
                r12 = rd32(r15);
                r15 += 4u;
                sh4_set_r(12, r12);
                return fr0;
            }
        } while (0);
        /* 8c049ae4  fldi0 fr0 */
        fr0 = 0.0f;
        /* 8c049ae6  add #52,r15 */
        r15 += 52u;
        /* 8c049ae8  lds.l @r15+,pr */
        pr = rd32(r15); r15 += 4u;
        /* 8c049aea  rts; 8c049aec  mov.l @r15+,r12 */
        r12 = rd32(r15);
        r15 += 4u;
        sh4_set_r(12, r12);
        return fr0;
    }
    /* 8c0499f4  fldi1 fr0 */
    fr0 = 1.0f;
    /* 8c0499f6  add #52,r15 */
    r15 += 52u;
    /* 8c0499f8  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c0499fa  rts; 8c0499fc  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12);
    return fr0;
}
