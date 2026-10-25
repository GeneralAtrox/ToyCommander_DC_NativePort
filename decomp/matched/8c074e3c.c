#include "tc_rt.h"

void fn_8c074e3c(s32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r0 = 0, r1 = 0, r2 = 0, r7 = 0, r11 = 0, r15 = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    r11 = sh4_r(11);
    r15 = 0x8cffe000u;
    fr4 = param_fr4;
    (void)r0; (void)r1; (void)r2; (void)r7; (void)r11; (void)r15; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c074e3c  mov.l r11,@-r15 */
    r15 -= 4u;
    wr32(r15, r11);
    /* 8c074e3e  add #-4,r15 */
    r15 -= 4u;
    /* 8c074e40  mov r5,r7 */
    /* 8c074e42  mov r6,r1 */
    /* 8c074e44  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c074e46  mov #12,r0 */
    /* 8c074e48  mov r4,r11 */
    /* 8c074e4a  add #20,r11 */
    r11 = (u32)param_r4 + 20u;
    /* 8c074e4c  mov r11,r2 */
    /* 8c074e4e  add #8,r2 */
    r2 = r11 + 8u;
    /* 8c074e50  mov.l r6,@r15 */
    wr32(r15, param_r6);
    /* 8c074e52  fmov.s @r7+,fr10 */
    fr10 = rdf32(param_r5);
    r7 = param_r5 + 4u;
    /* 8c074e54  fmov.s @r1+,fr8 */
    fr8 = rdf32(param_r6);
    r1 = param_r6 + 4u;
    /* 8c074e56  fmov.s @r7+,fr9 */
    fr9 = rdf32(r7);
    r7 += 4u;
    /* 8c074e58  fmov.s @r1+,fr7 */
    fr7 = rdf32(r1);
    r1 += 4u;
    /* 8c074e5a  fsub fr10,fr8 */
    fr8 = fr8 - fr10;
    /* 8c074e5c  fmov.s @r7,fr6 */
    fr6 = rdf32(r7);
    /* 8c074e5e  fmov.s @r1,fr5 */
    fr5 = rdf32(r1);
    /* 8c074e60  fsub fr9,fr7 */
    fr7 = fr7 - fr9;
    /* 8c074e62  fsub fr6,fr5 */
    fr5 = fr5 - fr6;
    /* 8c074e64  fmac fr0,fr8,fr10 */
    fr10 = sh4_fmac(fr0, fr8, fr10);
    /* 8c074e66  fmac fr0,fr7,fr9 */
    fr9 = sh4_fmac(fr0, fr7, fr9);
    /* 8c074e68  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c074e6a  fmov.s fr6,@r2 */
    wrf32(r2, fr6);
    /* 8c074e6c  fmov.s fr9,@-r2 */
    r2 -= 4u;
    wrf32(r2, fr9);
    /* 8c074e6e  fmov.s fr10,@r11 */
    wrf32(r11, fr10);
    /* 8c074e70  fmov.s @(r0,r5),fr5 */
    fr5 = rdf32(param_r5 + 0xcu);
    /* 8c074e72  fmov.s @(r0,r6),fr3 */
    fr3 = rdf32(param_r6 + 0xcu);
    /* 8c074e74  mov #16,r0 */
    r0 = 0x10u;
    /* 8c074e76  fmov fr5,fr2 */
    /* 8c074e78  fsub fr5,fr3 */
    /* 8c074e7a  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr0, (fr3 - fr5), fr5);
    /* 8c074e7c  fmov.s fr2,@(r0,r4) */
    wrf32(r0 + (u32)param_r4, fr2);
    /* 8c074e7e  add #4,r15 */
    r15 += 4u;
    /* 8c074e80  rts; 8c074e82  mov.l @r15+,r11 */
    r11 = rd32(r15);
    r15 += 4u;
    sh4_set_r(11, r11);
    return;
}
