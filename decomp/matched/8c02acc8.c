#include "tc_rt.h"

void fn_8c02acc8(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, r13 = 0, r15 = 0, t = 0, pr = 0, fpul = 0, arg_s0 = 0;
    f32 fr0 = 0.0f, fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r8 = sh4_r(8);
    r9 = sh4_r(9);
    r10 = sh4_r(10);
    r11 = sh4_r(11);
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    fr5 = param_fr5;
    pr = 0x8cfff000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)r13; (void)r15; (void)t; (void)pr; (void)fpul; (void)arg_s0; (void)fr0; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c02acc8  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c02acca  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c02accc  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c02acce  mov.l r10,@-r15 */
    r15 -= 4u;
    wr32(r15, r10);
    /* 8c02acd0  mov.l r9,@-r15 */
    r15 -= 4u;
    wr32(r15, r9);
    /* 8c02acd2  mov.l r8,@-r15 */
    r15 -= 4u;
    wr32(r15, r8);
    /* 8c02acd4  sts.l pr,@-r15 */
    r15 -= 4u;
    wr32(r15, pr);
    /* 8c02acd6  add #-44,r15 */
    r15 -= 44u;
    /* 8c02acd8  mov #4,r0 */
    r0 = 0x4u;
    /* 8c02acda  mov.l @(0x8c02af90),r2 */
    /* 8c02acdc  mov #1,r3 */
    /* 8c02acde  mov r15,r13 */
    /* 8c02ace0  mov #65,r1 */
    /* 8c02ace2  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c02ace4  fmov.s fr5,@(r0,r15) */
    wrf32(r0 + r15, fr5);
    /* 8c02ace6  mova @(0x8c02af88),r0 */
    /* 8c02ace8  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c02af88u);
    /* 8c02acea  mov #8,r0 */
    r0 = 0x8u;
    /* 8c02acec  add #40,r13 */
    r13 = r15 + 40u;
    /* 8c02acee  mov r4,r10 */
    r10 = r4;
    /* 8c02acf0  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c02acf2  mova @(0x8c02af8c),r0 */
    /* 8c02acf4  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c02af8cu);
    /* 8c02acf6  mov #32,r0 */
    r0 = 0x20u;
    /* 8c02acf8  mov #90,r9 */
    r9 = 0x5au;
    /* 8c02acfa  mov r5,r11 */
    r11 = r5;
    /* 8c02acfc  fmov.s fr3,@(r0,r15) */
    wrf32(r0 + r15, fr3);
    /* 8c02acfe  mov #0,r0 */
    /* 8c02ad00  mov #48,r8 */
    r8 = 0x30u;
    /* 8c02ad02  mov.b r0,@(1,r13) */
    wr8(r13 + 1u, (u8)0x0u);
    /* 8c02ad04  mov.l r3,@r2 */
    wr32(0x8c0d35ccu, 0x1u);
    /* 8c02ad06  mov r0,r3 */
    /* 8c02ad08  mov.b r1,@r13 */
    wr8(r13, (u8)0x41u);
    /* 8c02ad0a  mov.l r3,@(20,r15) */
    wr32(r15 + 20u, 0x0u);
    for (;;) {
        /* 8c02ad0c  mov.l @(20,r15),r3 */
        r3 = rd32(r15 + 20u);
        /* 8c02ad0e  mova @(0x8c02af94),r0 */
        /* 8c02ad10  mov #0,r12 */
        r12 = 0x0u;
        /* 8c02ad12  mov r3,r2 */
        r2 = r3;
        /* 8c02ad14  shll2 r3 */
        r3 <<= 3;
        /* 8c02ad16  shll r3 */
        /* 8c02ad18  sub r2,r3 */
        r3 -= r2;
        /* 8c02ad1a  mov.l r3,@(12,r15) */
        wr32(r15 + 12u, r3);
        /* 8c02ad1c  mov.l @(20,r15),r2 */
        /* 8c02ad1e  fmov.s @r15,fr2 */
        /* 8c02ad20  lds r2,fpul */
        /* 8c02ad22  fmov.s @r0,fr0 */
        /* 8c02ad24  mov #32,r0 */
        /* 8c02ad26  float fpul,fr3 */
        /* 8c02ad28  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(rdf32(0x8c02af94u), ((f32)(s32)rd32(r15 + 20u)), rdf32(r15));
        /* 8c02ad2a  fmov.s @(r0,r15),fr3 */
        fr3 = rdf32(r15 + 0x20u);
        /* 8c02ad2c  mov #16,r0 */
        r0 = 0x10u;
        /* 8c02ad2e  fadd fr3,fr2 */
        fr2 = fr2 + fr3;
        /* 8c02ad30  fmov.s fr2,@(r0,r15) */
        wrf32(r0 + r15, fr2);
        for (;;) {
            /* 8c02ad32  lds r12,fpul */
            fpul = r12;
            /* 8c02ad34  mov #8,r0 */
            /* 8c02ad36  mov.l r13,@-r15 */
            r15 -= 4u;
            wr32(r15, r13);
            /* 8c02ad38  mov r11,r5 */
            /* 8c02ad3a  fmov.s @(r0,r15),fr6 */
            fr6 = rdf32(r15 + 0x8u);
            /* 8c02ad3c  mov #20,r0 */
            /* 8c02ad3e  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            /* 8c02ad40  fmov.s @(r0,r15),fr5 */
            fr5 = rdf32(r15 + 0x14u);
            /* 8c02ad42  mova @(0x8c02af94),r0 */
            /* 8c02ad44  mov.l @(16,r15),r6 */
            r6 = rd32(r15 + 16u);
            /* 8c02ad46  fmov.s @r0,fr2 */
            fr2 = rdf32(0x8c02af94u);
            /* 8c02ad48  mov #4,r0 */
            /* 8c02ad4a  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x4u);
            /* 8c02ad4c  mov #12,r0 */
            /* 8c02ad4e  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0xcu);
            /* 8c02ad50  add r12,r6 */
            r6 += r12;
            /* 8c02ad52  fmul fr2,fr3 */
            /* 8c02ad54  mov #1,r7 */
            /* 8c02ad56  fsub fr1,fr3 */
            /* 8c02ad58  fmov fr3,fr4 */
            /* 8c02ad5a  fadd fr0,fr4 */
            fr4 = ((fr3 * fr2) - fr1) + fr0;
            /* 8c02ad5c  bsr 0x8c02abfc; 8c02ad5e  mov r10,r4 */
            r4 = r10;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
            arg_s0 = rd32(r15);
            a.r[0] = r10;
            a.r[1] = r11;
            a.r[2] = r6;
            a.r[3] = 0x1u;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.s[0] = arg_s0;
            r0 = tc_call(0x8c02abfcu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c02ad60  mov.b @r13,r2 */
            /* 8c02ad62  add #1,r2 */
            /* 8c02ad64  mov.b r2,@r13 */
            wr8(r13, (u8)((u32)(s32)(s8)rd8(r13) + 1u));
            /* 8c02ad66  mov.b @r13,r3 */
            /* 8c02ad68  cmp/gt r9,r3 */
            t = (s32)(u32)(s32)(s8)rd8(r13) > (s32)r9;
            /* 8c02ad6a  bf/s 0x8c02ad70; 8c02ad6c  add #4,r15 */
            r15 += 4u;
            if (t) {
                /* 8c02ad6e  mov.b r8,@r13 */
                wr8(r13, (u8)r8);
            }
            /* 8c02ad70  add #1,r12 */
            r12 += 1u;
            /* 8c02ad72  mov.l r13,@-r15 */
            r15 -= 4u;
            wr32(r15, r13);
            /* 8c02ad74  lds r12,fpul */
            fpul = r12;
            /* 8c02ad76  mov #8,r0 */
            /* 8c02ad78  fmov.s @(r0,r15),fr6 */
            fr6 = rdf32(r15 + 0x8u);
            /* 8c02ad7a  mov #20,r0 */
            /* 8c02ad7c  fmov.s @(r0,r15),fr5 */
            fr5 = rdf32(r15 + 0x14u);
            /* 8c02ad7e  mova @(0x8c02af94),r0 */
            /* 8c02ad80  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            /* 8c02ad82  fmov.s @r0,fr2 */
            fr2 = rdf32(0x8c02af94u);
            /* 8c02ad84  mov #4,r0 */
            /* 8c02ad86  mov.l @(16,r15),r6 */
            r6 = rd32(r15 + 16u);
            /* 8c02ad88  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x4u);
            /* 8c02ad8a  mov #12,r0 */
            /* 8c02ad8c  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0xcu);
            /* 8c02ad8e  mov r11,r5 */
            /* 8c02ad90  add r12,r6 */
            r6 += r12;
            /* 8c02ad92  fmul fr2,fr3 */
            /* 8c02ad94  mov #1,r7 */
            /* 8c02ad96  fsub fr1,fr3 */
            /* 8c02ad98  fmov fr3,fr4 */
            /* 8c02ad9a  fadd fr0,fr4 */
            fr4 = ((fr3 * fr2) - fr1) + fr0;
            /* 8c02ad9c  bsr 0x8c02abfc; 8c02ad9e  mov r10,r4 */
            r4 = r10;
            sh4_set_r(12, r12);
            arg_s0 = rd32(r15);
            a.r[0] = r10;
            a.r[1] = r11;
            a.r[2] = r6;
            a.r[3] = 0x1u;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.s[0] = arg_s0;
            r0 = tc_call(0x8c02abfcu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c02ada0  mov.b @r13,r2 */
            /* 8c02ada2  add #1,r2 */
            /* 8c02ada4  mov.b r2,@r13 */
            wr8(r13, (u8)((u32)(s32)(s8)rd8(r13) + 1u));
            /* 8c02ada6  mov.b @r13,r3 */
            /* 8c02ada8  cmp/gt r9,r3 */
            t = (s32)(u32)(s32)(s8)rd8(r13) > (s32)r9;
            /* 8c02adaa  bf/s 0x8c02adb0; 8c02adac  add #4,r15 */
            r15 += 4u;
            if (t) {
                /* 8c02adae  mov.b r8,@r13 */
                wr8(r13, (u8)r8);
            }
            /* 8c02adb0  add #1,r12 */
            r12 += 1u;
            /* 8c02adb2  mov.l r13,@-r15 */
            r15 -= 4u;
            wr32(r15, r13);
            /* 8c02adb4  lds r12,fpul */
            fpul = r12;
            /* 8c02adb6  mov #8,r0 */
            /* 8c02adb8  fmov.s @(r0,r15),fr6 */
            fr6 = rdf32(r15 + 0x8u);
            /* 8c02adba  mov #20,r0 */
            /* 8c02adbc  fmov.s @(r0,r15),fr5 */
            fr5 = rdf32(r15 + 0x14u);
            /* 8c02adbe  mova @(0x8c02af94),r0 */
            /* 8c02adc0  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            /* 8c02adc2  fmov.s @r0,fr2 */
            fr2 = rdf32(0x8c02af94u);
            /* 8c02adc4  mov #4,r0 */
            /* 8c02adc6  mov.l @(16,r15),r6 */
            r6 = rd32(r15 + 16u);
            /* 8c02adc8  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x4u);
            /* 8c02adca  mov #12,r0 */
            /* 8c02adcc  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0xcu);
            /* 8c02adce  mov r11,r5 */
            /* 8c02add0  add r12,r6 */
            r6 += r12;
            /* 8c02add2  fmul fr2,fr3 */
            /* 8c02add4  mov #1,r7 */
            /* 8c02add6  fsub fr1,fr3 */
            /* 8c02add8  fmov fr3,fr4 */
            /* 8c02adda  fadd fr0,fr4 */
            fr4 = ((fr3 * fr2) - fr1) + fr0;
            /* 8c02addc  bsr 0x8c02abfc; 8c02adde  mov r10,r4 */
            r4 = r10;
            sh4_set_r(12, r12);
            arg_s0 = rd32(r15);
            a.r[0] = r10;
            a.r[1] = r11;
            a.r[2] = r6;
            a.r[3] = 0x1u;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.s[0] = arg_s0;
            r0 = tc_call(0x8c02abfcu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c02ade0  mov.b @r13,r2 */
            /* 8c02ade2  add #1,r2 */
            /* 8c02ade4  mov.b r2,@r13 */
            wr8(r13, (u8)((u32)(s32)(s8)rd8(r13) + 1u));
            /* 8c02ade6  mov.b @r13,r3 */
            /* 8c02ade8  cmp/gt r9,r3 */
            t = (s32)(u32)(s32)(s8)rd8(r13) > (s32)r9;
            /* 8c02adea  bf/s 0x8c02adf0; 8c02adec  add #4,r15 */
            r15 += 4u;
            if (t) {
                /* 8c02adee  mov.b r8,@r13 */
                wr8(r13, (u8)r8);
            }
            /* 8c02adf0  add #1,r12 */
            r12 += 1u;
            /* 8c02adf2  mov.l r13,@-r15 */
            r15 -= 4u;
            wr32(r15, r13);
            /* 8c02adf4  lds r12,fpul */
            fpul = r12;
            /* 8c02adf6  mov #8,r0 */
            /* 8c02adf8  fmov.s @(r0,r15),fr6 */
            fr6 = rdf32(r15 + 0x8u);
            /* 8c02adfa  mov #20,r0 */
            /* 8c02adfc  fmov.s @(r0,r15),fr5 */
            fr5 = rdf32(r15 + 0x14u);
            /* 8c02adfe  mova @(0x8c02af94),r0 */
            /* 8c02ae00  float fpul,fr3 */
            fr3 = (f32)(s32)fpul;
            /* 8c02ae02  fmov.s @r0,fr2 */
            fr2 = rdf32(0x8c02af94u);
            /* 8c02ae04  mov #4,r0 */
            /* 8c02ae06  mov.l @(16,r15),r6 */
            r6 = rd32(r15 + 16u);
            /* 8c02ae08  fmov.s @(r0,r15),fr1 */
            fr1 = rdf32(r15 + 0x4u);
            /* 8c02ae0a  mov #12,r0 */
            /* 8c02ae0c  fmov.s @(r0,r15),fr0 */
            fr0 = rdf32(r15 + 0xcu);
            /* 8c02ae0e  mov r11,r5 */
            /* 8c02ae10  add r12,r6 */
            r6 += r12;
            /* 8c02ae12  fmul fr2,fr3 */
            /* 8c02ae14  mov #1,r7 */
            /* 8c02ae16  fsub fr1,fr3 */
            /* 8c02ae18  fmov fr3,fr4 */
            /* 8c02ae1a  fadd fr0,fr4 */
            fr4 = ((fr3 * fr2) - fr1) + fr0;
            /* 8c02ae1c  bsr 0x8c02abfc; 8c02ae1e  mov r10,r4 */
            r4 = r10;
            sh4_set_r(12, r12);
            arg_s0 = rd32(r15);
            a.r[0] = r10;
            a.r[1] = r11;
            a.r[2] = r6;
            a.r[3] = 0x1u;
            a.fr[0] = fr4;
            a.fr[1] = fr5;
            a.fr[2] = fr6;
            a.s[0] = arg_s0;
            r0 = tc_call(0x8c02abfcu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
            /* 8c02ae20  mov.b @r13,r2 */
            /* 8c02ae22  add #1,r2 */
            /* 8c02ae24  mov.b r2,@r13 */
            wr8(r13, (u8)((u32)(s32)(s8)rd8(r13) + 1u));
            /* 8c02ae26  mov.b @r13,r3 */
            /* 8c02ae28  cmp/gt r9,r3 */
            t = (s32)(u32)(s32)(s8)rd8(r13) > (s32)r9;
            /* 8c02ae2a  bf/s 0x8c02ae30; 8c02ae2c  add #4,r15 */
            r15 += 4u;
            if (t) {
                /* 8c02ae2e  mov.b r8,@r13 */
                wr8(r13, (u8)r8);
            }
            /* 8c02ae30  mov #3,r3 */
            /* 8c02ae32  add #1,r12 */
            r12 += 1u;
            /* 8c02ae34  cmp/ge r3,r12 */
            /* 8c02ae36  bt 0x8c02ae3c */
            if ((s32)r12 >= (s32)0x3u) break;
            /* 8c02ae38  bra 0x8c02ad32; 8c02ae3a  nop */
        }
        /* 8c02ae3c  mov #7,r1 */
        /* 8c02ae3e  cmp/ge r1,r12 */
        /* 8c02ae40  bt 0x8c02ae88 */
        if ((s32)r12 < (s32)0x7u) {
            do {
                /* 8c02ae42  lds r12,fpul */
                fpul = r12;
                /* 8c02ae44  mov #8,r0 */
                /* 8c02ae46  mov.l r13,@-r15 */
                r15 -= 4u;
                wr32(r15, r13);
                /* 8c02ae48  mov r11,r5 */
                /* 8c02ae4a  fmov.s @(r0,r15),fr6 */
                fr6 = rdf32(r15 + 0x8u);
                /* 8c02ae4c  mov #20,r0 */
                /* 8c02ae4e  float fpul,fr3 */
                fr3 = (f32)(s32)fpul;
                /* 8c02ae50  fmov.s @(r0,r15),fr5 */
                fr5 = rdf32(r15 + 0x14u);
                /* 8c02ae52  mova @(0x8c02af94),r0 */
                /* 8c02ae54  mov.l @(16,r15),r6 */
                r6 = rd32(r15 + 16u);
                /* 8c02ae56  fmov.s @r0,fr2 */
                fr2 = rdf32(0x8c02af94u);
                /* 8c02ae58  mov #4,r0 */
                /* 8c02ae5a  fmov.s @(r0,r15),fr1 */
                fr1 = rdf32(r15 + 0x4u);
                /* 8c02ae5c  mov #12,r0 */
                /* 8c02ae5e  fmov.s @(r0,r15),fr0 */
                fr0 = rdf32(r15 + 0xcu);
                /* 8c02ae60  add r12,r6 */
                r6 += r12;
                /* 8c02ae62  fmul fr2,fr3 */
                /* 8c02ae64  mov #1,r7 */
                /* 8c02ae66  fsub fr1,fr3 */
                /* 8c02ae68  fmov fr3,fr4 */
                /* 8c02ae6a  fadd fr0,fr4 */
                fr4 = ((fr3 * fr2) - fr1) + fr0;
                /* 8c02ae6c  bsr 0x8c02abfc; 8c02ae6e  mov r10,r4 */
                r4 = r10;
                sh4_set_r(12, r12);
                arg_s0 = rd32(r15);
                a.r[0] = r10;
                a.r[1] = r11;
                a.r[2] = r6;
                a.r[3] = 0x1u;
                a.fr[0] = fr4;
                a.fr[1] = fr5;
                a.fr[2] = fr6;
                a.s[0] = arg_s0;
                r0 = tc_call(0x8c02abfcu, &a);
                r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12); r13 = sh4_r(13);
                /* 8c02ae70  mov.b @r13,r2 */
                /* 8c02ae72  add #1,r2 */
                /* 8c02ae74  mov.b r2,@r13 */
                wr8(r13, (u8)((u32)(s32)(s8)rd8(r13) + 1u));
                /* 8c02ae76  mov.b @r13,r3 */
                /* 8c02ae78  cmp/gt r9,r3 */
                t = (s32)(u32)(s32)(s8)rd8(r13) > (s32)r9;
                /* 8c02ae7a  bf/s 0x8c02ae80; 8c02ae7c  add #4,r15 */
                r15 += 4u;
                if (t) {
                    /* 8c02ae7e  mov.b r8,@r13 */
                    wr8(r13, (u8)r8);
                }
                /* 8c02ae80  mov #7,r3 */
                /* 8c02ae82  add #1,r12 */
                r12 += 1u;
                /* 8c02ae84  cmp/ge r3,r12 */
                /* 8c02ae86  bf 0x8c02ae42 */
            } while ((s32)r12 < (s32)0x7u);
        }
        /* 8c02ae88  mov.l @(20,r15),r1 */
        /* 8c02ae8a  mov #5,r3 */
        /* 8c02ae8c  add #1,r1 */
        r1 = rd32(r15 + 20u) + 1u;
        /* 8c02ae8e  cmp/ge r3,r1 */
        t = (s32)r1 >= (s32)0x5u;
        /* 8c02ae90  bt/s 0x8c02ae98; 8c02ae92  mov.l r1,@(20,r15) */
        wr32(r15 + 20u, r1);
        if (t) break;
        /* 8c02ae94  bra 0x8c02ad0c; 8c02ae96  nop */
    }
    /* 8c02ae98  mov.l @(0x8c02af98),r1 */
    /* 8c02ae9a  mov #8,r0 */
    /* 8c02ae9c  mov #35,r6 */
    /* 8c02ae9e  mov r11,r5 */
    /* 8c02aea0  mov.l r1,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x8c09f988u);
    /* 8c02aea2  mov #1,r7 */
    /* 8c02aea4  mov.l @(24,r15),r3 */
    r3 = rd32(r15 + 24u);
    /* 8c02aea6  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0x8u);
    /* 8c02aea8  mov #4,r0 */
    /* 8c02aeaa  lds r3,fpul */
    /* 8c02aeac  fmov.s @(r0,r15),fr2 */
    /* 8c02aeae  mova @(0x8c02af94),r0 */
    /* 8c02aeb0  fmov.s @r0,fr0 */
    /* 8c02aeb2  mov #36,r0 */
    /* 8c02aeb4  float fpul,fr3 */
    /* 8c02aeb6  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(rdf32(0x8c02af94u), ((f32)(s32)r3), rdf32(r15 + 0x4u));
    /* 8c02aeb8  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x24u);
    /* 8c02aeba  mov #32,r0 */
    r0 = 0x20u;
    /* 8c02aebc  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c02aebe  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    /* 8c02aec0  mov #4,r0 */
    /* 8c02aec2  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c02aec4  mov #12,r0 */
    /* 8c02aec6  fmov.s @(r0,r15),fr1 */
    fr1 = rdf32(r15 + 0xcu);
    /* 8c02aec8  mov #28,r0 */
    r0 = 0x1cu;
    /* 8c02aeca  fmov fr2,fr5 */
    fr5 = fr2;
    /* 8c02aecc  fsub fr3,fr1 */
    fr1 = fr1 - fr3;
    /* 8c02aece  fmov fr1,fr4 */
    fr4 = fr1;
    /* 8c02aed0  fmov.s fr1,@(r0,r15) */
    wrf32(r0 + r15, fr1);
    /* 8c02aed2  bsr 0x8c02abfc; 8c02aed4  mov r10,r4 */
    r4 = r10;
    sh4_set_r(12, r12);
    arg_s0 = rd32(r15);
    a.r[0] = r10;
    a.r[1] = r11;
    a.r[2] = 0x23u;
    a.r[3] = 0x1u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.s[0] = arg_s0;
    r0 = tc_call(0x8c02abfcu, &a);
    r10 = sh4_r(10); r11 = sh4_r(11);
    /* 8c02aed6  mov.l @(0x8c02af9c),r2 */
    /* 8c02aed8  mov #12,r0 */
    /* 8c02aeda  mov r11,r5 */
    /* 8c02aedc  mov #36,r6 */
    /* 8c02aede  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x8c09f98cu);
    /* 8c02aee0  mov #1,r7 */
    /* 8c02aee2  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0xcu);
    /* 8c02aee4  mov #36,r0 */
    /* 8c02aee6  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x24u);
    /* 8c02aee8  mova @(0x8c02af94),r0 */
    /* 8c02aeea  fmov.s @r0,fr3 */
    /* 8c02aeec  mov #32,r0 */
    /* 8c02aeee  fmov.s @(r0,r15),fr4 */
    /* 8c02aef0  fadd fr3,fr4 */
    fr4 = rdf32(r15 + 0x20u) + rdf32(0x8c02af94u);
    /* 8c02aef2  bsr 0x8c02abfc; 8c02aef4  mov r10,r4 */
    r4 = r10;
    arg_s0 = rd32(r15);
    a.r[0] = r10;
    a.r[1] = r11;
    a.r[2] = 0x24u;
    a.r[3] = 0x1u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.s[0] = arg_s0;
    r0 = tc_call(0x8c02abfcu, &a);
    r10 = sh4_r(10); r11 = sh4_r(11);
    /* 8c02aef6  mov.l @(0x8c02afa0),r2 */
    /* 8c02aef8  mov #16,r0 */
    /* 8c02aefa  mov r11,r5 */
    /* 8c02aefc  mov #37,r6 */
    /* 8c02aefe  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x8c09f990u);
    /* 8c02af00  mov #1,r7 */
    /* 8c02af02  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0x10u);
    /* 8c02af04  mov #40,r0 */
    /* 8c02af06  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x28u);
    /* 8c02af08  mova @(0x8c02afa4),r0 */
    /* 8c02af0a  fmov.s @r0,fr3 */
    /* 8c02af0c  mov #36,r0 */
    /* 8c02af0e  fmov.s @(r0,r15),fr4 */
    /* 8c02af10  fadd fr3,fr4 */
    fr4 = rdf32(r15 + 0x24u) + rdf32(0x8c02afa4u);
    /* 8c02af12  bsr 0x8c02abfc; 8c02af14  mov r10,r4 */
    r4 = r10;
    arg_s0 = rd32(r15);
    a.r[0] = r10;
    a.r[1] = r11;
    a.r[2] = 0x25u;
    a.r[3] = 0x1u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.s[0] = arg_s0;
    r0 = tc_call(0x8c02abfcu, &a);
    r10 = sh4_r(10); r11 = sh4_r(11);
    /* 8c02af16  mov.l @(0x8c02afa8),r2 */
    /* 8c02af18  mov #20,r0 */
    /* 8c02af1a  mov r11,r5 */
    /* 8c02af1c  mov #38,r6 */
    /* 8c02af1e  mov.l r2,@-r15 */
    r15 -= 4u;
    wr32(r15, 0x8c09f994u);
    /* 8c02af20  mov #1,r7 */
    /* 8c02af22  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0x14u);
    /* 8c02af24  mov #44,r0 */
    /* 8c02af26  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x2cu);
    /* 8c02af28  mova @(0x8c02af8c),r0 */
    /* 8c02af2a  fmov.s @r0,fr3 */
    /* 8c02af2c  mov #40,r0 */
    /* 8c02af2e  fmov.s @(r0,r15),fr4 */
    /* 8c02af30  fadd fr3,fr4 */
    fr4 = rdf32(r15 + 0x28u) + rdf32(0x8c02af8cu);
    /* 8c02af32  bsr 0x8c02abfc; 8c02af34  mov r10,r4 */
    r4 = r10;
    arg_s0 = rd32(r15);
    a.r[0] = r10;
    a.r[1] = r11;
    a.r[2] = 0x26u;
    a.r[3] = 0x1u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.s[0] = arg_s0;
    r0 = tc_call(0x8c02abfcu, &a);
    r10 = sh4_r(10); r11 = sh4_r(11);
    /* 8c02af36  mov.l @(0x8c02afac),r2 */
    /* 8c02af38  mov #24,r0 */
    /* 8c02af3a  mov r11,r5 */
    /* 8c02af3c  mov #39,r6 */
    r6 = 0x27u;
    /* 8c02af3e  mov.l @r2,r3 */
    r3 = rd32(0x8c0d3870u);
    /* 8c02af40  mov #0,r7 */
    r7 = 0x0u;
    /* 8c02af42  mov.l r3,@-r15 */
    r15 -= 4u;
    wr32(r15, r3);
    /* 8c02af44  fmov.s @(r0,r15),fr6 */
    fr6 = rdf32(r15 + 0x18u);
    /* 8c02af46  mov #48,r0 */
    /* 8c02af48  fmov.s @(r0,r15),fr5 */
    fr5 = rdf32(r15 + 0x30u);
    /* 8c02af4a  mova @(0x8c02afb0),r0 */
    /* 8c02af4c  fmov.s @r0,fr3 */
    /* 8c02af4e  mov #44,r0 */
    /* 8c02af50  fmov.s @(r0,r15),fr4 */
    /* 8c02af52  fadd fr3,fr4 */
    fr4 = rdf32(r15 + 0x2cu) + rdf32(0x8c02afb0u);
    /* 8c02af54  bsr 0x8c02abfc; 8c02af56  mov r10,r4 */
    r4 = r10;
    arg_s0 = rd32(r15);
    a.r[0] = r10;
    a.r[1] = r11;
    a.r[2] = 0x27u;
    a.r[3] = 0x0u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.s[0] = arg_s0;
    r0 = tc_call(0x8c02abfcu, &a);
    r10 = sh4_r(10); r11 = sh4_r(11);
    /* 8c02af58  add #20,r15 */
    r15 += 20u;
    /* 8c02af5a  mova @(0x8c02afb4),r0 */
    /* 8c02af5c  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c02af5e  fmov.s @r0,fr3 */
    fr3 = rdf32(0x8c02afb4u);
    /* 8c02af60  mov #36,r0 */
    r0 = 0x24u;
    /* 8c02af62  mov.l @(0x8c02afb8),r8 */
    r8 = 0x8c052568u;
    /* 8c02af64  mov #0,r12 */
    r12 = 0x0u;
    /* 8c02af66  fadd fr3,fr2 */
    fr2 = fr2 + fr3;
    /* 8c02af68  mov.l @(0x8c02afbc),r9 */
    r9 = 0x8c0a5a64u;
    /* 8c02af6a  fmov.s fr2,@(r0,r15) */
    wrf32(r0 + r15, fr2);
    do {
        /* 8c02af6c  mov.l @(0x8c02afc0),r2 */
        /* 8c02af6e  mov.l @r2,r3 */
        /* 8c02af70  cmp/eq r3,r12 */
        t = r12 == rd32(0x8c0a61a0u);
        /* 8c02af72  bf/s 0x8c02afcc; 8c02af74  mov.l @r9,r4 */
        r4 = rd32(r9);
        /* 8c02af76  mov.l @(0x8c02afc4),r3 */
        /* 8c02af78  mov.l @r3,r0 */
        /* 8c02af7a  cmp/eq #39,r0 */
        /* 8c02af7c  bt 0x8c02afcc */
        if (!t || rd32(0x8c0a61a4u) == 0x27u) {
            /* 8c02afcc  mov.l @(0x8c02b070),r2 */
            /* 8c02afce  jsr @r2; 8c02afd0  mov r10,r5 */
            r5 = r10;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
            a.r[0] = r4;
            a.r[1] = r10;
            a.r[2] = r6;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.s[0] = 0;
            r0 = tc_call(0x8c0286eeu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9);
        } else {
            /* 8c02af7e  mov.l @(0x8c02afc8),r3 */
            /* 8c02af80  jsr @r3; 8c02af82  mov r11,r5 */
            r5 = r11;
            sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(12, r12);
            a.r[0] = r4;
            a.r[1] = r11;
            a.r[2] = r6;
            a.r[3] = 0;
            a.fr[0] = 0;
            a.fr[1] = 0;
            a.fr[2] = 0;
            a.s[0] = 0;
            r0 = tc_call(0x8c0286eeu, &a);
            r8 = sh4_r(8); r9 = sh4_r(9);
            /* 8c02af84  bra 0x8c02afd2; 8c02af86  nop */
        }
        /* 8c02afd2  mova @(0x8c02b074),r0 */
        /* 8c02afd4  fldi0 fr6 */
        fr6 = 0.0f;
        /* 8c02afd6  fmov.s @r0,fr4 */
        fr4 = rdf32(0x8c02b074u);
        /* 8c02afd8  fldi0 fr5 */
        fr5 = 0.0f;
        /* 8c02afda  jsr @r8; 8c02afdc  mov.l @r9,r4 */
        r4 = rd32(r9);
        a.r[0] = r4;
        a.r[1] = r5;
        a.r[2] = r6;
        a.r[3] = r7;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.s[0] = rd32(r15);
        r0 = tc_call(r8, &a);
        r12 = sh4_r(12); r13 = sh4_r(13);
        /* 8c02afde  mov.l @(0x8c02b078),r0 */
        /* 8c02afe0  mov #0,r4 */
        /* 8c02afe2  lds r12,fpul */
        fpul = r12;
        /* 8c02afe4  mov r13,r6 */
        r6 = r13;
        /* 8c02afe6  mov.b @(r0,r12),r3 */
        r3 = (u32)(s32)(s8)rd8(r12 + 0x8c0a61a8u);
        /* 8c02afe8  mov #4,r0 */
        /* 8c02afea  mov #1,r5 */
        /* 8c02afec  float fpul,fr3 */
        fr3 = (f32)(s32)fpul;
        /* 8c02afee  mov.b r3,@r13 */
        wr8(r13, (u8)r3);
        /* 8c02aff0  fmov.s @(r0,r15),fr6 */
        fr6 = rdf32(r15 + 0x4u);
        /* 8c02aff2  mov #36,r0 */
        /* 8c02aff4  fmov.s @(r0,r15),fr5 */
        fr5 = rdf32(r15 + 0x24u);
        /* 8c02aff6  mova @(0x8c02b07c),r0 */
        /* 8c02aff8  fmov.s @r0,fr2 */
        fr2 = rdf32(0x8c02b07cu);
        /* 8c02affa  mova @(0x8c02b080),r0 */
        /* 8c02affc  fmov.s @r15,fr1 */
        fr1 = rdf32(r15);
        /* 8c02affe  fmul fr2,fr3 */
        fr3 = fr3 * fr2;
        /* 8c02b000  fmov.s @r0,fr0 */
        fr0 = rdf32(0x8c02b080u);
        /* 8c02b002  mov.l @(0x8c02b084),r3 */
        /* 8c02b004  fsub fr1,fr3 */
        /* 8c02b006  fmov fr3,fr4 */
        fr4 = (fr3 - fr1);
        /* 8c02b008  jsr @r3; 8c02b00a  fadd fr0,fr4 */
        fr4 = fr4 + fr0;
        a.r[0] = 0x0u;
        a.r[1] = 0x1u;
        a.r[2] = r13;
        a.r[3] = 0;
        a.fr[0] = fr4;
        a.fr[1] = fr5;
        a.fr[2] = fr6;
        a.s[0] = 0;
        r0 = tc_call(0x8c052c78u, &a);
        r8 = sh4_r(8); r9 = sh4_r(9); r10 = sh4_r(10); r11 = sh4_r(11); r12 = sh4_r(12);
        /* 8c02b00c  mov #3,r2 */
        /* 8c02b00e  add #1,r12 */
        r12 += 1u;
        /* 8c02b010  cmp/ge r2,r12 */
        /* 8c02b012  bf 0x8c02af6c */
    } while ((s32)r12 < (s32)0x3u);
    /* 8c02b014  add #44,r15 */
    r15 += 44u;
    /* 8c02b016  lds.l @r15+,pr */
    pr = rd32(r15); r15 += 4u;
    /* 8c02b018  mov.l @r15+,r8 */
    r8 = rd32(r15);
    r15 += 4u;
    /* 8c02b01a  mov.l @r15+,r9 */
    r9 = rd32(r15);
    r15 += 4u;
    /* 8c02b01c  mov.l @r15+,r10 */
    r10 = rd32(r15);
    r15 += 4u;
    /* 8c02b01e  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    /* 8c02b020  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c02b022  rts; 8c02b024  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(8, r8); sh4_set_r(9, r9); sh4_set_r(10, r10); sh4_set_r(11, r11); sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
