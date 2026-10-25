#include "tc_rt.h"

void fn_8c074e08(s32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r0 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f;
    r4 = (u32)param_r4;
    r5 = (u32)param_r5;
    r6 = (u32)param_r6;
    fr4 = param_fr4;
    (void)r0; (void)r4; (void)r5; (void)r6; (void)r7; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9;
    /* 8c074e08  mov r6,r7 */
    r7 = r6;
    /* 8c074e0a  mov r5,r6 */
    /* 8c074e0c  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c074e0e  mov r4,r0 */
    r0 = r4;
    /* 8c074e10  nop */
    /* 8c074e12  mov r6,r4 */
    r4 = r5;
    /* 8c074e14  mov r7,r6 */
    /* 8c074e16  fmov.s @r4+,fr8 */
    fr8 = rdf32(r4);
    r4 += 4u;
    /* 8c074e18  add #20,r0 */
    r0 += 20u;
    /* 8c074e1a  fmov.s @r6+,fr6 */
    fr6 = rdf32(r7);
    r6 = r7 + 4u;
    /* 8c074e1c  mov r0,r5 */
    /* 8c074e1e  fmov.s @r4+,fr9 */
    fr9 = rdf32(r4);
    r4 += 4u;
    /* 8c074e20  add #8,r5 */
    r5 = r0 + 8u;
    /* 8c074e22  fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4u;
    /* 8c074e24  fsub fr8,fr6 */
    fr6 = fr6 - fr8;
    /* 8c074e26  fmov.s @r4,fr5 */
    fr5 = rdf32(r4);
    /* 8c074e28  fmov.s @r6,fr4 */
    fr4 = rdf32(r6);
    /* 8c074e2a  fsub fr9,fr7 */
    fr7 = fr7 - fr9;
    /* 8c074e2c  fsub fr5,fr4 */
    fr4 = fr4 - fr5;
    /* 8c074e2e  fmac fr0,fr6,fr8 */
    fr8 = sh4_fmac(fr0, fr6, fr8);
    /* 8c074e30  fmac fr0,fr7,fr9 */
    fr9 = sh4_fmac(fr0, fr7, fr9);
    /* 8c074e32  fmac fr0,fr4,fr5 */
    fr5 = sh4_fmac(fr0, fr4, fr5);
    /* 8c074e34  fmov.s fr5,@r5 */
    wrf32(r5, fr5);
    /* 8c074e36  fmov.s fr9,@-r5 */
    r5 -= 4u;
    wrf32(r5, fr9);
    /* 8c074e38  rts; 8c074e3a  fmov.s fr8,@r0 */
    wrf32(r0, fr8);
    return;
}
