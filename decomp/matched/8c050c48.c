#include "tc_rt.h"

void fn_8c050c48(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r5 = 0, r7 = 0, r12 = 0, r13 = 0, r15 = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    r5 = (u32)param_r5;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r5; (void)r7; (void)r12; (void)r13; (void)r15; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c050c48  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c050c4a  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c050c4c  add #-24,r15 */
    r15 -= 24u;
    /* 8c050c4e  tst r5,r5 */
    /* 8c050c50  bf 0x8c050c56 */
    if (r5 != 0) {
        /* 8c050c56  mov r5,r12 */
        /* 8c050c58  mov r6,r7 */
        /* 8c050c5a  mov r15,r1 */
        /* 8c050c5c  add #12,r1 */
        r1 = r15 + 12u;
        /* 8c050c5e  mov r1,r13 */
        /* 8c050c60  add #8,r13 */
        r13 = r1 + 8u;
        /* 8c050c62  mov.l r5,@r15 */
        wr32(r15, r5);
        /* 8c050c64  fmov.s @r12+,fr7 */
        fr7 = rdf32(r5);
        r12 = r5 + 4u;
        /* 8c050c66  fmov.s @r7+,fr10 */
        fr10 = rdf32(param_r6);
        r7 = param_r6 + 4u;
        /* 8c050c68  fmov.s @r12+,fr8 */
        fr8 = rdf32(r12);
        r12 += 4u;
        /* 8c050c6a  fmov.s @r7+,fr9 */
        fr9 = rdf32(r7);
        r7 += 4u;
        /* 8c050c6c  fsub fr7,fr10 */
        fr10 = fr10 - fr7;
        /* 8c050c6e  fmov.s @r12,fr5 */
        fr5 = rdf32(r12);
        /* 8c050c70  mov r15,r12 */
        /* 8c050c72  fmov.s @r7,fr6 */
        fr6 = rdf32(r7);
        /* 8c050c74  mov r15,r7 */
        /* 8c050c76  add #12,r7 */
        r7 = r15 + 12u;
        /* 8c050c78  fsub fr8,fr9 */
        fr9 = fr9 - fr8;
        /* 8c050c7a  fsub fr5,fr6 */
        fr6 = fr6 - fr5;
        /* 8c050c7c  fmov fr4,fr8 */
        fr8 = fr4;
        /* 8c050c7e  add #12,r12 */
        r12 = r15 + 12u;
        /* 8c050c80  fmov.s fr6,@r13 */
        wrf32(r13, fr6);
        /* 8c050c82  fmov.s fr9,@-r13 */
        r13 -= 4u;
        wrf32(r13, fr9);
        /* 8c050c84  mov r12,r13 */
        /* 8c050c86  add #8,r13 */
        r13 = r12 + 8u;
        /* 8c050c88  fmov.s fr10,@r1 */
        wrf32(r1, fr10);
        /* 8c050c8a  fmov.s @r7+,fr6 */
        fr6 = rdf32(r7);
        r7 += 4u;
        /* 8c050c8c  fmov.s @r7+,fr7 */
        fr7 = rdf32(r7);
        r7 += 4u;
        /* 8c050c8e  fmul fr8,fr6 */
        fr6 = fr6 * fr8;
        /* 8c050c90  fmov.s @r7,fr5 */
        fr5 = rdf32(r7);
        /* 8c050c92  fmul fr8,fr7 */
        fr7 = fr7 * fr8;
        /* 8c050c94  fmul fr8,fr5 */
        fr5 = fr5 * fr8;
        /* 8c050c96  mov r15,r2 */
        /* 8c050c98  add #12,r2 */
        r2 = r15 + 12u;
        /* 8c050c9a  fmov.s fr5,@r13 */
        wrf32(r13, fr5);
        /* 8c050c9c  mov r5,r7 */
        /* 8c050c9e  fmov.s fr7,@-r13 */
        r13 -= 4u;
        wrf32(r13, fr7);
        /* 8c050ca0  mov r4,r13 */
        /* 8c050ca2  fmov.s fr6,@r12 */
        wrf32(r12, fr6);
        /* 8c050ca4  mov r2,r12 */
        /* 8c050ca6  add #8,r13 */
        r13 = param_r4 + 8u;
        /* 8c050ca8  mov.l r2,@r15 */
        wr32(r15, r2);
        /* 8c050caa  fmov.s @r7+,fr10 */
        fr10 = rdf32(r5);
        r7 = r5 + 4u;
        /* 8c050cac  mov r4,r1 */
        r1 = param_r4;
        /* 8c050cae  fmov.s @r12+,fr7 */
        fr7 = rdf32(r2);
        r12 = r2 + 4u;
        /* 8c050cb0  fmov.s @r7+,fr9 */
        fr9 = rdf32(r7);
        r7 += 4u;
        /* 8c050cb2  fmov.s @r12+,fr8 */
        fr8 = rdf32(r12);
        r12 += 4u;
        /* 8c050cb4  fadd fr7,fr10 */
        fr10 = fr10 + fr7;
        /* 8c050cb6  fmov.s @r7,fr6 */
        fr6 = rdf32(r7);
        /* 8c050cb8  mov r15,r7 */
        /* 8c050cba  fmov.s @r12,fr5 */
        fr5 = rdf32(r12);
        /* 8c050cbc  fadd fr8,fr9 */
        fr9 = fr9 + fr8;
        /* 8c050cbe  mov r5,r12 */
        /* 8c050cc0  add #12,r12 */
        r12 = r5 + 12u;
        /* 8c050cc2  fadd fr5,fr6 */
        fr6 = fr6 + fr5;
        /* 8c050cc4  add #4,r7 */
        r7 = r15 + 4u;
        /* 8c050cc6  fmov.s fr6,@r13 */
        wrf32(r13, fr6);
        /* 8c050cc8  fmov.s fr9,@-r13 */
        r13 -= 4u;
        wrf32(r13, fr9);
        /* 8c050cca  mov r6,r13 */
        /* 8c050ccc  add #12,r13 */
        r13 = param_r6 + 12u;
        /* 8c050cce  fmov.s fr10,@r1 */
        wrf32(r1, fr10);
        /* 8c050cd0  mov.w @r12,r3 */
        /* 8c050cd2  mov.w @r13,r2 */
        /* 8c050cd4  sub r3,r2 */
        /* 8c050cd6  mov.w r2,@r7 */
        wr16(r7, (u16)((u32)(s32)(s16)rd16(r13) - (u32)(s32)(s16)rd16(r12)));
        /* 8c050cd8  mov.w @(2,r12),r0 */
        r0 = (u32)(s32)(s16)rd16(r12 + 2u);
        /* 8c050cda  fmov fr4,fr2 */
        fr2 = fr4;
        /* 8c050cdc  mov r0,r3 */
        r3 = r0;
        /* 8c050cde  mov.w @(2,r13),r0 */
        r0 = (u32)(s32)(s16)rd16(r13 + 2u);
        /* 8c050ce0  fmov fr4,fr5 */
        fr5 = fr4;
        /* 8c050ce2  sub r3,r0 */
        r0 -= r3;
        /* 8c050ce4  mov.w r0,@(2,r7) */
        wr16(r7 + 2u, (u16)r0);
        /* 8c050ce6  mov.w @(4,r12),r0 */
        /* 8c050ce8  mov r0,r3 */
        r3 = (u32)(s32)(s16)rd16(r12 + 4u);
        /* 8c050cea  mov.w @(4,r13),r0 */
        r0 = (u32)(s32)(s16)rd16(r13 + 4u);
        /* 8c050cec  mov r15,r13 */
        /* 8c050cee  add #4,r13 */
        r13 = r15 + 4u;
        /* 8c050cf0  sub r3,r0 */
        r0 -= r3;
        /* 8c050cf2  mov.w r0,@(4,r7) */
        wr16(r7 + 4u, (u16)r0);
        /* 8c050cf4  mov r15,r7 */
        /* 8c050cf6  add #4,r7 */
        r7 = r15 + 4u;
        /* 8c050cf8  mov.w @r7,r3 */
        /* 8c050cfa  lds r3,fpul */
        /* 8c050cfc  float fpul,fr3 */
        /* 8c050cfe  fmul fr3,fr2 */
        /* 8c050d00  ftrc fr2,fpul */
        fpul = (u32)sh4_ftrc((fr2 * ((f32)(s32)(u32)(s32)(s16)rd16(r7))));
        /* 8c050d02  fmov fr5,fr2 */
        fr2 = fr5;
        /* 8c050d04  sts fpul,r3 */
        /* 8c050d06  mov.w r3,@r13 */
        wr16(r13, (u16)fpul);
        /* 8c050d08  mov.w @(2,r7),r0 */
        /* 8c050d0a  mov r0,r3 */
        /* 8c050d0c  lds r3,fpul */
        /* 8c050d0e  float fpul,fr3 */
        /* 8c050d10  fmul fr3,fr2 */
        /* 8c050d12  ftrc fr2,fpul */
        fpul = (u32)sh4_ftrc((fr2 * ((f32)(s32)(u32)(s32)(s16)rd16(r7 + 2u))));
        /* 8c050d14  sts fpul,r0 */
        /* 8c050d16  mov.w r0,@(2,r13) */
        wr16(r13 + 2u, (u16)fpul);
        /* 8c050d18  mov r1,r12 */
        /* 8c050d1a  mov.w @(4,r7),r0 */
        r0 = (u32)(s32)(s16)rd16(r7 + 4u);
        /* 8c050d1c  mov r15,r7 */
        /* 8c050d1e  fmov fr5,fr2 */
        fr2 = fr5;
        /* 8c050d20  add #4,r7 */
        r7 = r15 + 4u;
        /* 8c050d22  mov r0,r3 */
        /* 8c050d24  lds r3,fpul */
        fpul = r0;
        /* 8c050d26  add #12,r12 */
        r12 = r1 + 12u;
        /* 8c050d28  float fpul,fr3 */
        /* 8c050d2a  fmul fr3,fr2 */
        /* 8c050d2c  ftrc fr2,fpul */
        fpul = (u32)sh4_ftrc((fr2 * ((f32)(s32)fpul)));
        /* 8c050d2e  sts fpul,r0 */
        /* 8c050d30  mov.w r0,@(4,r13) */
        wr16(r13 + 4u, (u16)fpul);
        /* 8c050d32  mov r5,r13 */
        /* 8c050d34  add #12,r13 */
        r13 = r5 + 12u;
        /* 8c050d36  mov.w @r7,r3 */
        /* 8c050d38  mov.w @r13,r2 */
        /* 8c050d3a  add r3,r2 */
        /* 8c050d3c  mov.w r2,@r12 */
        wr16(r12, (u16)((u32)(s32)(s16)rd16(r13) + (u32)(s32)(s16)rd16(r7)));
        /* 8c050d3e  mov.w @(2,r7),r0 */
        /* 8c050d40  mov r0,r3 */
        /* 8c050d42  mov.w @(2,r13),r0 */
        /* 8c050d44  add r3,r0 */
        /* 8c050d46  mov.w r0,@(2,r12) */
        wr16(r12 + 2u, (u16)((u32)(s32)(s16)rd16(r13 + 2u) + (u32)(s32)(s16)rd16(r7 + 2u)));
        /* 8c050d48  mov.w @(4,r7),r0 */
        /* 8c050d4a  mov r0,r3 */
        /* 8c050d4c  mov.w @(4,r13),r0 */
        /* 8c050d4e  add r3,r0 */
        /* 8c050d50  mov.w r0,@(4,r12) */
        wr16(r12 + 4u, (u16)((u32)(s32)(s16)rd16(r13 + 4u) + (u32)(s32)(s16)rd16(r7 + 4u)));
        /* 8c050d52  mov #20,r0 */
        r0 = 0x14u;
        /* 8c050d54  fmov.s @(r0,r5),fr5 */
        fr5 = rdf32(r5 + 0x14u);
        /* 8c050d56  fmov.s @(r0,r6),fr3 */
        /* 8c050d58  fmov fr5,fr2 */
        /* 8c050d5a  fsub fr5,fr3 */
        /* 8c050d5c  fmov fr4,fr0 */
        /* 8c050d5e  fmac fr0,fr3,fr2 */
        fr2 = sh4_fmac(fr4, (rdf32(param_r6 + 0x14u) - fr5), fr5);
        /* 8c050d60  bra 0x8c050dca; 8c050d62  fmov.s fr2,@(r0,r4) */
        wrf32(r0 + param_r4, fr2);
    } else {
        /* 8c050c52  bra 0x8c050d64; 8c050c54  nop */
        /* 8c050d64  mov r6,r5 */
        /* 8c050d66  fmov.s @r5+,fr6 */
        fr6 = rdf32(param_r6);
        r5 = param_r6 + 4u;
        /* 8c050d68  fmov fr4,fr8 */
        fr8 = fr4;
        /* 8c050d6a  mov r4,r7 */
        /* 8c050d6c  fmov.s @r5+,fr7 */
        fr7 = rdf32(r5);
        r5 += 4u;
        /* 8c050d6e  add #8,r7 */
        r7 = param_r4 + 8u;
        /* 8c050d70  fmov fr8,fr2 */
        fr2 = fr8;
        /* 8c050d72  mov r4,r13 */
        r13 = param_r4;
        /* 8c050d74  fmov.s @r5,fr5 */
        fr5 = rdf32(r5);
        /* 8c050d76  fmul fr8,fr7 */
        fr7 = fr7 * fr8;
        /* 8c050d78  mov r13,r5 */
        /* 8c050d7a  add #12,r5 */
        r5 = r13 + 12u;
        /* 8c050d7c  fmul fr8,fr5 */
        fr5 = fr5 * fr8;
        /* 8c050d7e  fmul fr8,fr6 */
        fr6 = fr6 * fr8;
        /* 8c050d80  fmov.s fr5,@r7 */
        wrf32(r7, fr5);
        /* 8c050d82  fmov.s fr7,@-r7 */
        r7 -= 4u;
        wrf32(r7, fr7);
        /* 8c050d84  mov r6,r7 */
        /* 8c050d86  add #12,r7 */
        r7 = param_r6 + 12u;
        /* 8c050d88  fmov fr8,fr5 */
        fr5 = fr8;
        /* 8c050d8a  fmov.s fr6,@r13 */
        wrf32(r13, fr6);
        /* 8c050d8c  mov.w @r7,r3 */
        /* 8c050d8e  lds r3,fpul */
        /* 8c050d90  float fpul,fr3 */
        /* 8c050d92  fmul fr3,fr2 */
        /* 8c050d94  ftrc fr2,fpul */
        fpul = (u32)sh4_ftrc((fr2 * ((f32)(s32)(u32)(s32)(s16)rd16(r7))));
        /* 8c050d96  fmov fr5,fr2 */
        fr2 = fr5;
        /* 8c050d98  sts fpul,r3 */
        /* 8c050d9a  mov.w r3,@r5 */
        wr16(r5, (u16)fpul);
        /* 8c050d9c  mov.w @(2,r7),r0 */
        /* 8c050d9e  mov r0,r3 */
        /* 8c050da0  lds r3,fpul */
        /* 8c050da2  float fpul,fr3 */
        /* 8c050da4  fmul fr3,fr2 */
        fr2 = fr2 * ((f32)(s32)(u32)(s32)(s16)rd16(r7 + 2u));
        /* 8c050da6  fmov fr5,fr0 */
        fr0 = fr5;
        /* 8c050da8  ftrc fr2,fpul */
        fpul = (u32)sh4_ftrc(fr2);
        /* 8c050daa  fmov fr5,fr2 */
        fr2 = fr5;
        /* 8c050dac  sts fpul,r0 */
        /* 8c050dae  mov.w r0,@(2,r5) */
        wr16(r5 + 2u, (u16)fpul);
        /* 8c050db0  mov.w @(4,r7),r0 */
        /* 8c050db2  mov r0,r3 */
        /* 8c050db4  lds r3,fpul */
        /* 8c050db6  float fpul,fr3 */
        /* 8c050db8  fmul fr3,fr2 */
        fr2 = fr2 * ((f32)(s32)(u32)(s32)(s16)rd16(r7 + 4u));
        /* 8c050dba  fldi0 fr3 */
        fr3 = 0.0f;
        /* 8c050dbc  ftrc fr2,fpul */
        fpul = (u32)sh4_ftrc(fr2);
        /* 8c050dbe  sts fpul,r0 */
        /* 8c050dc0  mov.w r0,@(4,r5) */
        wr16(r5 + 4u, (u16)fpul);
        /* 8c050dc2  mov #20,r0 */
        r0 = 0x14u;
        /* 8c050dc4  fmov.s @(r0,r6),fr2 */
        /* 8c050dc6  fmac fr0,fr2,fr3 */
        fr3 = sh4_fmac(fr0, rdf32(param_r6 + 0x14u), fr3);
        /* 8c050dc8  fmov.s fr3,@(r0,r4) */
        wrf32(r0 + param_r4, fr3);
    }
    /* 8c050dca  add #24,r15 */
    r15 += 24u;
    /* 8c050dcc  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c050dce  rts; 8c050dd0  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
