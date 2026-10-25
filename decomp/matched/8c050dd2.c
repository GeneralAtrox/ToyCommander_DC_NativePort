#include "tc_rt.h"

void fn_8c050dd2(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r7 = 0, r12 = 0, r13 = 0, r15 = 0, fpul = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    r12 = sh4_r(12);
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r7; (void)r12; (void)r13; (void)r15; (void)fpul; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c050dd2  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c050dd4  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c050dd6  add #-28,r15 */
    r15 -= 28u;
    /* 8c050dd8  mov r5,r7 */
    /* 8c050dda  fmov.s @r7+,fr6 */
    fr6 = rdf32(param_r5);
    r7 = param_r5 + 4u;
    /* 8c050ddc  fmov fr4,fr8 */
    fr8 = fr4;
    /* 8c050dde  mov r15,r12 */
    /* 8c050de0  fmov.s @r7+,fr7 */
    fr7 = rdf32(r7);
    r7 += 4u;
    /* 8c050de2  fmul fr8,fr6 */
    fr6 = fr6 * fr8;
    /* 8c050de4  add #16,r12 */
    r12 = r15 + 16u;
    /* 8c050de6  fldi1 fr3 */
    fr3 = 1.0f;
    /* 8c050de8  fmov.s @r7,fr5 */
    fr5 = rdf32(r7);
    /* 8c050dea  fmul fr8,fr7 */
    fr7 = fr7 * fr8;
    /* 8c050dec  mov r12,r13 */
    /* 8c050dee  mov r6,r7 */
    /* 8c050df0  fmul fr8,fr5 */
    fr5 = fr5 * fr8;
    /* 8c050df2  add #8,r13 */
    r13 = r12 + 8u;
    /* 8c050df4  fsub fr4,fr3 */
    fr3 = fr3 - fr4;
    /* 8c050df6  mov r15,r2 */
    /* 8c050df8  fmov.s fr5,@r13 */
    wrf32(r13, fr5);
    /* 8c050dfa  fmov.s fr7,@-r13 */
    r13 -= 4u;
    wrf32(r13, fr7);
    /* 8c050dfc  mov r4,r13 */
    /* 8c050dfe  fmov.s fr6,@r12 */
    wrf32(r12, fr6);
    /* 8c050e00  add #8,r13 */
    r13 = param_r4 + 8u;
    /* 8c050e02  mov r4,r12 */
    r12 = param_r4;
    /* 8c050e04  fmov.s fr3,@r15 */
    wrf32(r15, fr3);
    /* 8c050e06  fmov.s @r7+,fr6 */
    fr6 = rdf32(param_r6);
    r7 = param_r6 + 4u;
    /* 8c050e08  fmov.s @r7+,fr7 */
    fr7 = rdf32(r7);
    r7 += 4u;
    /* 8c050e0a  fmul fr3,fr6 */
    fr6 = fr6 * fr3;
    /* 8c050e0c  fmov.s @r7,fr5 */
    fr5 = rdf32(r7);
    /* 8c050e0e  fmul fr3,fr7 */
    fr7 = fr7 * fr3;
    /* 8c050e10  fmul fr3,fr5 */
    fr5 = fr5 * fr3;
    /* 8c050e12  fmov.s fr5,@r13 */
    wrf32(r13, fr5);
    /* 8c050e14  fmov.s fr7,@-r13 */
    r13 -= 4u;
    wrf32(r13, fr7);
    /* 8c050e16  fmov.s fr6,@r12 */
    wrf32(r12, fr6);
    /* 8c050e18  mov r12,r7 */
    r7 = param_r4;
    /* 8c050e1a  mov r12,r1 */
    r1 = param_r4;
    /* 8c050e1c  mov r12,r13 */
    r13 = param_r4;
    /* 8c050e1e  add #16,r2 */
    r2 = r15 + 16u;
    /* 8c050e20  mov r2,r12 */
    /* 8c050e22  fmov fr4,fr2 */
    fr2 = fr4;
    /* 8c050e24  add #8,r13 */
    r13 += 8u;
    /* 8c050e26  mov.l r2,@(4,r15) */
    wr32(r15 + 4u, r2);
    /* 8c050e28  fmov.s @r7+,fr10 */
    fr10 = rdf32(r7);
    r7 += 4u;
    /* 8c050e2a  fmov.s @r12+,fr8 */
    fr8 = rdf32(r2);
    r12 = r2 + 4u;
    /* 8c050e2c  fmov.s @r7+,fr9 */
    fr9 = rdf32(r7);
    r7 += 4u;
    /* 8c050e2e  fmov.s @r12+,fr7 */
    fr7 = rdf32(r12);
    r12 += 4u;
    /* 8c050e30  fadd fr8,fr10 */
    fr10 = fr10 + fr8;
    /* 8c050e32  fmov.s @r7,fr6 */
    fr6 = rdf32(r7);
    /* 8c050e34  mov r5,r7 */
    /* 8c050e36  add #12,r7 */
    r7 = param_r5 + 12u;
    /* 8c050e38  fmov.s @r12,fr5 */
    fr5 = rdf32(r12);
    /* 8c050e3a  fadd fr7,fr9 */
    fr9 = fr9 + fr7;
    /* 8c050e3c  fadd fr5,fr6 */
    fr6 = fr6 + fr5;
    /* 8c050e3e  fmov fr4,fr5 */
    fr5 = fr4;
    /* 8c050e40  fmov.s fr6,@r13 */
    wrf32(r13, fr6);
    /* 8c050e42  fmov.s fr9,@-r13 */
    r13 -= 4u;
    wrf32(r13, fr9);
    /* 8c050e44  mov r15,r13 */
    /* 8c050e46  add #8,r13 */
    r13 = r15 + 8u;
    /* 8c050e48  fmov.s fr10,@r1 */
    wrf32(r1, fr10);
    /* 8c050e4a  mov.w @r7,r3 */
    /* 8c050e4c  lds r3,fpul */
    /* 8c050e4e  float fpul,fr3 */
    /* 8c050e50  fmul fr3,fr2 */
    /* 8c050e52  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc((fr2 * ((f32)(s32)(u32)(s32)(s16)rd16(r7))));
    /* 8c050e54  sts fpul,r3 */
    /* 8c050e56  mov.w r3,@r13 */
    wr16(r13, (u16)fpul);
    /* 8c050e58  mov.w @(2,r7),r0 */
    /* 8c050e5a  fmov fr5,fr2 */
    /* 8c050e5c  mov r0,r3 */
    /* 8c050e5e  lds r3,fpul */
    /* 8c050e60  float fpul,fr3 */
    /* 8c050e62  fmul fr3,fr2 */
    /* 8c050e64  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc((fr5 * ((f32)(s32)(u32)(s32)(s16)rd16(r7 + 2u))));
    /* 8c050e66  fmov fr5,fr2 */
    fr2 = fr5;
    /* 8c050e68  sts fpul,r0 */
    /* 8c050e6a  mov.w r0,@(2,r13) */
    wr16(r13 + 2u, (u16)fpul);
    /* 8c050e6c  mov.w @(4,r7),r0 */
    r0 = (u32)(s32)(s16)rd16(r7 + 4u);
    /* 8c050e6e  mov r6,r7 */
    /* 8c050e70  add #12,r7 */
    r7 = param_r6 + 12u;
    /* 8c050e72  mov r0,r3 */
    /* 8c050e74  lds r3,fpul */
    /* 8c050e76  float fpul,fr3 */
    /* 8c050e78  fmul fr3,fr2 */
    /* 8c050e7a  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc((fr2 * ((f32)(s32)r0)));
    /* 8c050e7c  sts fpul,r0 */
    /* 8c050e7e  mov.w r0,@(4,r13) */
    wr16(r13 + 4u, (u16)fpul);
    /* 8c050e80  mov r4,r13 */
    /* 8c050e82  mov.w @r7,r3 */
    r3 = (u32)(s32)(s16)rd16(r7);
    /* 8c050e84  add #12,r13 */
    r13 = param_r4 + 12u;
    /* 8c050e86  fmov.s @r15,fr2 */
    /* 8c050e88  lds r3,fpul */
    /* 8c050e8a  float fpul,fr3 */
    /* 8c050e8c  fmul fr3,fr2 */
    /* 8c050e8e  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc((rdf32(r15) * ((f32)(s32)r3)));
    /* 8c050e90  sts fpul,r3 */
    /* 8c050e92  mov.w r3,@r13 */
    wr16(r13, (u16)fpul);
    /* 8c050e94  mov.w @(2,r7),r0 */
    /* 8c050e96  mov r0,r3 */
    /* 8c050e98  lds r3,fpul */
    fpul = (u32)(s32)(s16)rd16(r7 + 2u);
    /* 8c050e9a  mov r15,r12 */
    /* 8c050e9c  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c050e9e  add #8,r12 */
    r12 = r15 + 8u;
    /* 8c050ea0  float fpul,fr3 */
    /* 8c050ea2  fmul fr3,fr2 */
    /* 8c050ea4  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc((fr2 * ((f32)(s32)fpul)));
    /* 8c050ea6  sts fpul,r0 */
    /* 8c050ea8  mov.w r0,@(2,r13) */
    wr16(r13 + 2u, (u16)fpul);
    /* 8c050eaa  mov.w @(4,r7),r0 */
    r0 = (u32)(s32)(s16)rd16(r7 + 4u);
    /* 8c050eac  mov r4,r7 */
    /* 8c050eae  fmov.s @r15,fr2 */
    fr2 = rdf32(r15);
    /* 8c050eb0  add #12,r7 */
    r7 = param_r4 + 12u;
    /* 8c050eb2  mov r0,r3 */
    /* 8c050eb4  lds r3,fpul */
    /* 8c050eb6  float fpul,fr3 */
    /* 8c050eb8  fmul fr3,fr2 */
    /* 8c050eba  ftrc fr2,fpul */
    fpul = (u32)sh4_ftrc((fr2 * ((f32)(s32)r0)));
    /* 8c050ebc  sts fpul,r0 */
    /* 8c050ebe  mov.w r0,@(4,r13) */
    wr16(r13 + 4u, (u16)fpul);
    /* 8c050ec0  mov r4,r13 */
    /* 8c050ec2  add #12,r13 */
    r13 = param_r4 + 12u;
    /* 8c050ec4  mov.w @r12,r3 */
    /* 8c050ec6  mov.w @r13,r2 */
    /* 8c050ec8  add r3,r2 */
    /* 8c050eca  mov.w r2,@r7 */
    wr16(r7, (u16)((u32)(s32)(s16)rd16(r13) + (u32)(s32)(s16)rd16(r12)));
    /* 8c050ecc  mov.w @(2,r12),r0 */
    /* 8c050ece  mov r0,r3 */
    /* 8c050ed0  mov.w @(2,r13),r0 */
    /* 8c050ed2  add r3,r0 */
    /* 8c050ed4  mov.w r0,@(2,r7) */
    wr16(r7 + 2u, (u16)((u32)(s32)(s16)rd16(r13 + 2u) + (u32)(s32)(s16)rd16(r12 + 2u)));
    /* 8c050ed6  mov.w @(4,r12),r0 */
    /* 8c050ed8  mov r0,r3 */
    /* 8c050eda  mov.w @(4,r13),r0 */
    /* 8c050edc  add r3,r0 */
    /* 8c050ede  mov.w r0,@(4,r7) */
    wr16(r7 + 4u, (u16)((u32)(s32)(s16)rd16(r13 + 4u) + (u32)(s32)(s16)rd16(r12 + 4u)));
    /* 8c050ee0  mov #20,r0 */
    r0 = 0x14u;
    /* 8c050ee2  fmov.s @(r0,r6),fr3 */
    /* 8c050ee4  fmov.s @r15,fr0 */
    /* 8c050ee6  fmov.s @(r0,r5),fr2 */
    /* 8c050ee8  fmul fr0,fr3 */
    /* 8c050eea  fmov fr5,fr0 */
    /* 8c050eec  fmac fr0,fr2,fr3 */
    fr3 = sh4_fmac(fr5, rdf32(param_r5 + 0x14u), (rdf32(param_r6 + 0x14u) * rdf32(r15)));
    /* 8c050eee  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + param_r4, fr3);
    /* 8c050ef0  add #28,r15 */
    r15 += 28u;
    /* 8c050ef2  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    /* 8c050ef4  rts; 8c050ef6  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(12, r12); sh4_set_r(13, r13);
    return;
}
