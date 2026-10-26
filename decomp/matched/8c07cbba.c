#include "tc_rt.h"

void fn_8c07cbba(s32 param_r4, u32 param_r5, s32 param_r6, s32 param_r7, s32 param_5, s32 param_6)
{
    u32 r0 = 0, r15 = 0, fpul = 0;
    f32 fr0 = 0.0f, fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f;
    (void)param_5;
    (void)param_6;
    r15 = 0x8cffe000u;
    (void)r0; (void)r15; (void)fpul; (void)fr0; (void)fr2; (void)fr3; (void)fr4; (void)fr5;
    /* 8c07cbba  lds r6,fpul */
    fpul = (u32)param_r6;
    /* 8c07cbbc  mova @(0x8c07cc9c),r0 */
    /* 8c07cbbe  fmov.s @r0,fr5 */
    fr5 = rdf32(0x8c07cc9cu);
    /* 8c07cbc0  mov.l @(0x8c07cca0),r1 */
    /* 8c07cbc2  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c07cbc4  mov.w @(0x8c07cc88),r0 */
    /* 8c07cbc6  fldi1 fr4 */
    fr4 = 1.0f;
    /* 8c07cbc8  fadd fr4,fr4 */
    fr4 = fr4 + fr4;
    /* 8c07cbca  fmov.s @(r0,r1),fr0 */
    fr0 = rdf32(0x8c0fcdf8u);
    /* 8c07cbcc  mov #60,r0 */
    /* 8c07cbce  fmov.s @(r0,r4),fr2 */
    fr2 = rdf32((u32)param_r4 + 0x3cu);
    /* 8c07cbd0  lds r7,fpul */
    fpul = (u32)param_r7;
    /* 8c07cbd2  fmul fr0,fr3 */
    /* 8c07cbd4  fmov fr4,fr0 */
    /* 8c07cbd6  mov.w @(0x8c07cc8a),r0 */
    /* 8c07cbd8  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr4, (fr3 * fr0), fr2);
    /* 8c07cbda  float fpul,fr3 */
    fr3 = (f32)(s32)fpul;
    /* 8c07cbdc  fadd fr5,fr2 */
    fr2 = fr2 + fr5;
    /* 8c07cbde  fmov.s fr2,@r5 */
    wrf32(param_r5, fr2);
    /* 8c07cbe0  fmov.s @(r0,r1),fr0 */
    fr0 = rdf32(0x8c0fcdfcu);
    /* 8c07cbe2  mov #64,r0 */
    /* 8c07cbe4  fmov.s @(r0,r4),fr2 */
    fr2 = rdf32((u32)param_r4 + 0x40u);
    /* 8c07cbe6  mov #4,r0 */
    r0 = 0x4u;
    /* 8c07cbe8  fmul fr0,fr3 */
    /* 8c07cbea  fmov fr4,fr0 */
    /* 8c07cbec  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr4, (fr3 * fr0), fr2);
    /* 8c07cbee  fadd fr5,fr2 */
    fr2 = fr2 + fr5;
    /* 8c07cbf0  fmov.s fr2,@(r0,r5) */
    wrf32(r0 + param_r5, fr2);
    /* 8c07cbf2  mov.l @r15,r3 */
    /* 8c07cbf4  mov.w @(0x8c07cc88),r0 */
    /* 8c07cbf6  lds r3,fpul */
    /* 8c07cbf8  float fpul,fr3 */
    fr3 = (f32)(s32)rd32(r15);
    /* 8c07cbfa  fmov.s @(r0,r1),fr0 */
    fr0 = rdf32(0x8c0fcdf8u);
    /* 8c07cbfc  mov #8,r0 */
    r0 = 0x8u;
    /* 8c07cbfe  fmov.s @r5,fr2 */
    /* 8c07cc00  fmul fr0,fr3 */
    /* 8c07cc02  fmov fr4,fr0 */
    /* 8c07cc04  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr4, (fr3 * fr0), rdf32(param_r5));
    /* 8c07cc06  fmov.s fr2,@(r0,r5) */
    wrf32(r0 + param_r5, fr2);
    /* 8c07cc08  mov.l @(4,r15),r3 */
    /* 8c07cc0a  mov.w @(0x8c07cc8a),r0 */
    /* 8c07cc0c  lds r3,fpul */
    fpul = rd32(r15 + 4u);
    /* 8c07cc0e  fmov.s @(r0,r1),fr0 */
    fr0 = rdf32(0x8c0fcdfcu);
    /* 8c07cc10  mov #4,r0 */
    /* 8c07cc12  fmov.s @(r0,r5),fr2 */
    fr2 = rdf32(param_r5 + 0x4u);
    /* 8c07cc14  mov #12,r0 */
    r0 = 0xcu;
    /* 8c07cc16  float fpul,fr3 */
    /* 8c07cc18  fmul fr0,fr3 */
    /* 8c07cc1a  fmov fr4,fr0 */
    /* 8c07cc1c  fmac fr0,fr3,fr2 */
    fr2 = sh4_fmac(fr4, (((f32)(s32)fpul) * fr0), fr2);
    /* 8c07cc1e  rts; 8c07cc20  fmov.s fr2,@(r0,r5) */
    wrf32(r0 + param_r5, fr2);
    return;
}
