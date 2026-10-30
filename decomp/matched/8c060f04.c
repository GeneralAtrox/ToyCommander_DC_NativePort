#include "tc_rt.h"

void fn_8c060f04(u32 param_1)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r12 = 0, r15 = 0, fpul = 0;
    f32 fr1 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f;
    r4 = (u32)param_1;
    r12 = sh4_r(12);
    r15 = 0x8cffe000u;
    (void)r0; (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r12; (void)r15; (void)fpul; (void)fr1; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6;
    /* 8c060f04  mov.l r12,@-r15 */
    r15 -= 4u;
    wr32(r15, r12);
    /* 8c060f06  add #-8,r15 */
    r15 -= 8u;
    /* 8c060f08  mov #44,r3 */
    /* 8c060f0a  mov.l r3,@r4 */
    wr32(r4, 0x2cu);
    /* 8c060f0c  mova @(0x8c061138),r0 */
    /* 8c060f0e  mov.l @(12,r4),r3 */
    r3 = rd32(r4 + 12u);
    /* 8c060f10  fmov.s @r0,fr4 */
    fr4 = rdf32(0x8c061138u);
    /* 8c060f12  mov #20,r0 */
    r0 = 0x14u;
    /* 8c060f14  lds r3,fpul */
    /* 8c060f16  float fpul,fr3 */
    /* 8c060f18  fmul fr4,fr3 */
    /* 8c060f1a  fneg fr3 */
    fr3 = -(((f32)(s32)r3) * fr4);
    /* 8c060f1c  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c060f1e  mov #24,r0 */
    r0 = 0x18u;
    /* 8c060f20  mov.l @(16,r4),r3 */
    /* 8c060f22  lds r3,fpul */
    /* 8c060f24  mov.l @(0x8c06113c),r3 */
    /* 8c060f26  float fpul,fr3 */
    /* 8c060f28  fmul fr4,fr3 */
    /* 8c060f2a  fneg fr3 */
    fr3 = -(((f32)(s32)rd32(r4 + 16u)) * fr4);
    /* 8c060f2c  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c060f2e  mova @(0x8c061140),r0 */
    /* 8c060f30  mov.l r4,@r3 */
    wr32(0x8c0fd5ecu, r4);
    /* 8c060f32  mov.l @(4,r4),r2 */
    r2 = rd32(r4 + 4u);
    /* 8c060f34  fmov.s @r0,fr5 */
    fr5 = rdf32(0x8c061140u);
    /* 8c060f36  mov #20,r0 */
    /* 8c060f38  lds r2,fpul */
    fpul = r2;
    /* 8c060f3a  fmov.s @(r0,r4),fr2 */
    fr2 = rdf32(r4 + 0x14u);
    /* 8c060f3c  mov.l @(0x8c061144),r2 */
    r2 = 0x8c0fd5f0u;
    /* 8c060f3e  float fpul,fr3 */
    /* 8c060f40  fsub fr2,fr3 */
    /* 8c060f42  fadd fr5,fr3 */
    fr3 = (((f32)(s32)fpul) - fr2) + fr5;
    /* 8c060f44  fmov.s fr3,@r2 */
    wrf32(r2, fr3);
    /* 8c060f46  mov.l @(8,r4),r1 */
    /* 8c060f48  lds r1,fpul */
    fpul = rd32(r4 + 8u);
    /* 8c060f4a  mov #24,r0 */
    /* 8c060f4c  fmov.s @(r0,r4),fr2 */
    fr2 = rdf32(r4 + 0x18u);
    /* 8c060f4e  mov #28,r0 */
    /* 8c060f50  mov.l @(0x8c061148),r1 */
    r1 = 0x8c0fd5f4u;
    /* 8c060f52  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c060f54  mov.l @(0x8c06114c),r5 */
    r5 = 0x8c0fd604u;
    /* 8c060f56  mov.l @(0x8c061150),r6 */
    r6 = 0x8c0fd608u;
    /* 8c060f58  fldi1 fr6 */
    fr6 = 1.0f;
    /* 8c060f5a  fmov fr6,fr1 */
    fr1 = fr6;
    /* 8c060f5c  fsub fr2,fr3 */
    /* 8c060f5e  fadd fr5,fr3 */
    fr3 = (fr3 - fr2) + fr5;
    /* 8c060f60  fmov.s fr3,@r1 */
    wrf32(r1, fr3);
    /* 8c060f62  mov.l @(12,r4),r3 */
    /* 8c060f64  fmov.s @(r0,r4),fr2 */
    /* 8c060f66  mov #32,r0 */
    /* 8c060f68  lds r3,fpul */
    /* 8c060f6a  float fpul,fr3 */
    /* 8c060f6c  fdiv fr2,fr3 */
    fr3 = ((f32)(s32)rd32(r4 + 12u)) / rdf32(r4 + 0x1cu);
    /* 8c060f6e  fmov.s fr3,@r5 */
    wrf32(r5, fr3);
    /* 8c060f70  mov.l @(16,r4),r3 */
    r3 = rd32(r4 + 16u);
    /* 8c060f72  fmov.s @(r0,r4),fr2 */
    fr2 = rdf32(r4 + 0x20u);
    /* 8c060f74  lds r3,fpul */
    fpul = r3;
    /* 8c060f76  mov.l @(0x8c061154),r3 */
    r3 = 0x8c0fd60cu;
    /* 8c060f78  float fpul,fr3 */
    /* 8c060f7a  fdiv fr2,fr3 */
    fr3 = ((f32)(s32)fpul) / fr2;
    /* 8c060f7c  fmov fr6,fr2 */
    fr2 = fr6;
    /* 8c060f7e  fmov.s fr3,@r6 */
    wrf32(r6, fr3);
    /* 8c060f80  fmov.s @r5,fr3 */
    /* 8c060f82  fdiv fr3,fr2 */
    fr2 = fr2 / rdf32(0x8c0fd604u);
    /* 8c060f84  fmov.s fr2,@r3 */
    wrf32(r3, fr2);
    /* 8c060f86  fmov.s @r6,fr3 */
    /* 8c060f88  mov #40,r0 */
    /* 8c060f8a  fdiv fr3,fr1 */
    fr1 = fr1 / rdf32(0x8c0fd608u);
    /* 8c060f8c  mov.l @(0x8c06115c),r1 */
    r1 = 0x8c0fd5f8u;
    /* 8c060f8e  mov.l @(0x8c061104),r5 */
    r5 = 0x8c0fd5fcu;
    /* 8c060f90  fmov fr6,fr2 */
    fr2 = fr6;
    /* 8c060f92  mov.l @(0x8c061134),r6 */
    r6 = 0x8c0fd618u;
    /* 8c060f94  mov.l @(0x8c061158),r2 */
    r2 = 0x8c0fd610u;
    /* 8c060f96  mov.l @(0x8c061160),r3 */
    r3 = 0x8c0fd600u;
    /* 8c060f98  fmov.s fr1,@r2 */
    wrf32(r2, fr1);
    /* 8c060f9a  fmov.s @(r0,r4),fr3 */
    fr3 = rdf32(r4 + 0x28u);
    /* 8c060f9c  mov #36,r0 */
    /* 8c060f9e  fmov.s fr3,@r1 */
    wrf32(r1, fr3);
    /* 8c060fa0  fmov.s @(r0,r4),fr3 */
    fr3 = rdf32(r4 + 0x24u);
    /* 8c060fa2  mov #28,r0 */
    /* 8c060fa4  fdiv fr3,fr2 */
    fr2 = fr2 / fr3;
    /* 8c060fa6  fmov.s fr3,@r5 */
    wrf32(r5, fr3);
    /* 8c060fa8  mov.l @(0x8c061128),r5 */
    r5 = 0x8c0fd614u;
    /* 8c060faa  fmov.s fr2,@r3 */
    wrf32(r3, fr2);
    /* 8c060fac  fmov.s @(r0,r4),fr3 */
    /* 8c060fae  mov #32,r0 */
    /* 8c060fb0  fmul fr4,fr3 */
    fr3 = rdf32(r4 + 0x1cu) * fr4;
    /* 8c060fb2  fmov.s fr3,@r5 */
    wrf32(r5, fr3);
    /* 8c060fb4  fmov.s @(r0,r4),fr3 */
    fr3 = rdf32(r4 + 0x20u);
    /* 8c060fb6  mov #4,r0 */
    r0 = 0x4u;
    /* 8c060fb8  mov.l @(0x8c061164),r4 */
    r4 = 0x8c0fd61cu;
    /* 8c060fba  fmul fr4,fr3 */
    fr3 = fr3 * fr4;
    /* 8c060fbc  mov r4,r1 */
    /* 8c060fbe  mov r4,r12 */
    r12 = 0x8c0fd61cu;
    /* 8c060fc0  fmov.s fr3,@r6 */
    wrf32(r6, fr3);
    /* 8c060fc2  fmov.s fr6,@r4 */
    wrf32(r4, fr6);
    /* 8c060fc4  fmov.s @r5,fr3 */
    fr3 = rdf32(0x8c0fd614u);
    /* 8c060fc6  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c060fc8  fmov.s @r4+,fr5 */
    fr5 = rdf32(0x8c0fd61cu);
    r4 = 0x8c0fd620u;
    /* 8c060fca  mov #4,r0 */
    r0 = 0x4u;
    /* 8c060fcc  mov r12,r5 */
    /* 8c060fce  add #4,r5 */
    r5 = 0x8c0fd620u;
    /* 8c060fd0  fmul fr5,fr5 */
    fr5 = fr5 * fr5;
    /* 8c060fd2  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c060fd4  mov r12,r4 */
    /* 8c060fd6  fmov fr4,fr0 */
    /* 8c060fd8  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr4, fr4, fr5);
    /* 8c060fda  fmov fr5,fr4 */
    /* 8c060fdc  fsrra fr4 */
    fr4 = sh4_fsrra(fr5);
    /* 8c060fde  fmov.s fr4,@(r0,r15) */
    wrf32(r0 + r15, fr4);
    /* 8c060fe0  mov #4,r0 */
    /* 8c060fe2  fmov.s @(r0,r15),fr3 */
    fr3 = rdf32(r15 + 0x4u);
    /* 8c060fe4  mov #4,r0 */
    r0 = 0x4u;
    /* 8c060fe6  fmov.s @r4+,fr5 */
    fr5 = rdf32(0x8c0fd61cu);
    r4 = 0x8c0fd620u;
    /* 8c060fe8  fmul fr3,fr5 */
    fr5 = fr5 * fr3;
    /* 8c060fea  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c060fec  mov.l @(0x8c061168),r4 */
    r4 = 0x8c0fd624u;
    /* 8c060fee  fmul fr3,fr4 */
    fr4 = fr4 * fr3;
    /* 8c060ff0  mov r4,r1 */
    /* 8c060ff2  fmov.s fr5,@r12 */
    wrf32(r12, fr5);
    /* 8c060ff4  mov r4,r12 */
    r12 = 0x8c0fd624u;
    /* 8c060ff6  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c060ff8  fmov.s fr6,@r4 */
    wrf32(r4, fr6);
    /* 8c060ffa  fmov.s @r6,fr3 */
    fr3 = rdf32(0x8c0fd618u);
    /* 8c060ffc  fmov.s fr3,@(r0,r4) */
    wrf32(r0 + r4, fr3);
    /* 8c060ffe  fmov.s @r4+,fr5 */
    fr5 = rdf32(0x8c0fd624u);
    r4 = 0x8c0fd628u;
    /* 8c061000  fmul fr5,fr5 */
    fr5 = fr5 * fr5;
    /* 8c061002  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c061004  fmov fr4,fr0 */
    /* 8c061006  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr4, fr4, fr5);
    /* 8c061008  fmov fr5,fr4 */
    /* 8c06100a  fsrra fr4 */
    fr4 = sh4_fsrra(fr5);
    /* 8c06100c  mov r12,r4 */
    /* 8c06100e  mov r12,r5 */
    /* 8c061010  add #4,r5 */
    r5 = 0x8c0fd628u;
    /* 8c061012  fmov.s fr4,@r15 */
    wrf32(r15, fr4);
    /* 8c061014  fmov.s @r4+,fr5 */
    fr5 = rdf32(0x8c0fd624u);
    r4 = 0x8c0fd628u;
    /* 8c061016  fmov.s @r15,fr3 */
    fr3 = rdf32(r15);
    /* 8c061018  fmov.s @r4,fr4 */
    fr4 = rdf32(r4);
    /* 8c06101a  fmul fr3,fr5 */
    fr5 = fr5 * fr3;
    /* 8c06101c  fmul fr3,fr4 */
    fr4 = fr4 * fr3;
    /* 8c06101e  fmov.s fr5,@r12 */
    wrf32(r12, fr5);
    /* 8c061020  fmov.s fr4,@r5 */
    wrf32(r5, fr4);
    /* 8c061022  add #8,r15 */
    r15 += 8u;
    /* 8c061024  rts; 8c061026  mov.l @r15+,r12 */
    r12 = rd32(r15);
    r15 += 4u;
    sh4_set_r(4, r4); sh4_set_r(5, r5); sh4_set_r(6, r6); sh4_set_r(12, r12);
    return;
}
