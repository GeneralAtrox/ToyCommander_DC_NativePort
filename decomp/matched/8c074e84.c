#include "tc_rt.h"

void fn_8c074e84(s32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r1 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r13 = 0, r15 = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    r13 = sh4_r(13);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r1; (void)r2; (void)r3; (void)r4; (void)r5; (void)r6; (void)r7; (void)r13; (void)r15; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c074e84  mov.l r13,@-r15 */
    r15 -= 4u;
    wr32(r15, r13);
    /* 8c074e86  add #-4,r15 */
    r15 -= 4u;
    /* 8c074e88  mov r6,r3 */
    /* 8c074e8a  mov r5,r7 */
    /* 8c074e8c  add #24,r3 */
    r3 = r6 + 24u;
    /* 8c074e8e  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c074e90  add #24,r7 */
    r7 = r5 + 24u;
    /* 8c074e92  mov r3,r1 */
    /* 8c074e94  mov r4,r2 */
    /* 8c074e96  add #16,r2 */
    r2 = r4 + 16u;
    /* 8c074e98  mov r2,r13 */
    /* 8c074e9a  add #4,r13 */
    r13 = r2 + 4u;
    /* 8c074e9c  mov.l r3,@r15 */
    wr32(r15, r3);
    /* 8c074e9e  fmov.s @r7+,fr8 */
    fr8 = rdf32(r7);
    r7 += 4u;
    /* 8c074ea0  fmov.s @r1+,fr7 */
    fr7 = rdf32(r3);
    r1 = r3 + 4u;
    /* 8c074ea2  fmov.s @r7,fr6 */
    fr6 = rdf32(r7);
    /* 8c074ea4  mov r5,r7 */
    /* 8c074ea6  fsub fr8,fr7 */
    fr7 = fr7 - fr8;
    /* 8c074ea8  fmov.s @r1,fr5 */
    fr5 = rdf32(r1);
    /* 8c074eaa  add #12,r7 */
    r7 = r5 + 12u;
    /* 8c074eac  fsub fr6,fr5 */
    fr5 = fr5 - fr6;
    /* 8c074eae  fmac fr0,fr7,fr8 */
    fr8 = sh4_fmac(fr0, fr7, fr8);
    /* 8c074eb0  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c074eb2  fmov.s fr8,@r2 */
    wrf32(r2, fr8);
    /* 8c074eb4  mov r6,r2 */
    /* 8c074eb6  add #12,r2 */
    r2 = r6 + 12u;
    /* 8c074eb8  fmov.s fr6,@r13 */
    wrf32(r13, fr6);
    /* 8c074eba  mov.l r2,@r15 */
    wr32(r15, r2);
    /* 8c074ebc  mov r4,r2 */
    /* 8c074ebe  add #36,r2 */
    r2 = r4 + 36u;
    /* 8c074ec0  mov.l @r15,r1 */
    r1 = rd32(r15);
    /* 8c074ec2  fmov.s @r7+,fr10 */
    fr10 = rdf32(r7);
    r7 += 4u;
    /* 8c074ec4  mov r2,r13 */
    /* 8c074ec6  add #8,r13 */
    r13 = r2 + 8u;
    /* 8c074ec8  fmov.s @r1+,fr7 */
    fr7 = rdf32(r1);
    r1 += 4u;
    /* 8c074eca  fmov.s @r7+,fr9 */
    fr9 = rdf32(r7);
    r7 += 4u;
    /* 8c074ecc  fmov.s @r1+,fr8 */
    fr8 = rdf32(r1);
    r1 += 4u;
    /* 8c074ece  fsub fr10,fr7 */
    fr7 = fr7 - fr10;
    /* 8c074ed0  fmov.s @r7,fr6 */
    fr6 = rdf32(r7);
    /* 8c074ed2  mov r6,r7 */
    r7 = r6;
    /* 8c074ed4  fmov.s @r1,fr5 */
    fr5 = rdf32(r1);
    /* 8c074ed6  fsub fr9,fr8 */
    fr8 = fr8 - fr9;
    /* 8c074ed8  mov r5,r6 */
    /* 8c074eda  fsub fr6,fr5 */
    fr5 = fr5 - fr6;
    /* 8c074edc  fmac fr0,fr7,fr10 */
    fr10 = sh4_fmac(fr0, fr7, fr10);
    /* 8c074ede  fmac fr0,fr8,fr9 */
    fr9 = sh4_fmac(fr0, fr8, fr9);
    /* 8c074ee0  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c074ee2  fmov.s fr6,@r13 */
    wrf32(r13, fr6);
    /* 8c074ee4  fmov.s fr9,@-r13 */
    r13 -= 4u;
    wrf32(r13, fr9);
    /* 8c074ee6  mov r4,r13 */
    r13 = r4;
    /* 8c074ee8  mov r6,r4 */
    r4 = r5;
    /* 8c074eea  mov r7,r6 */
    /* 8c074eec  add #52,r13 */
    r13 += 52u;
    /* 8c074eee  fmov.s fr10,@r2 */
    wrf32(r2, fr10);
    /* 8c074ef0  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c074ef2  mov r13,r5 */
    /* 8c074ef4  fmov.s @r6+,fr6 */
    fr6 = rdf32(r7);
    r6 = r7 + 4u;
    /* 8c074ef6  add #8,r5 */
    r5 = r13 + 8u;
    /* 8c074ef8  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c074efa  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c074efc  fsub fr9,fr6 */
    fr6 = fr6 - fr9;
    /* 8c074efe  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c074f00  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c074f02  fsub fr8,fr7 */
    fr7 = fr7 - fr8;
    /* 8c074f04  fmac fr0,fr6,fr9 */
    fr9 = sh4_fmac(fr0, fr6, fr9);
    /* 8c074f06  fsub fr5,fr4 */
    /* 8c074f08  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr0, (fr4 - fr5), fr5);
    /* 8c074f0a  fmac fr0,fr7,fr8 */
    fr8 = sh4_fmac(fr0, fr7, fr8);
    /* 8c074f0c  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c074f0e  fmov.s fr8,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr8);
    /* 8c074f10  fmov.s fr9,@r13 */
    wrf32(r13, fr9);
    /* 8c074f12  add #4,r15 */
    r15 += 4u;
    /* 8c074f14  rts; 8c074f16  mov.l @r15+,r13 */
    r13 = rd32(r15);
    r15 += 4u;
    sh4_set_r(13, r13);
    return;
}
