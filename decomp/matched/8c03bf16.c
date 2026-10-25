#include "tc_rt.h"

u32 fn_8c03bf16(f32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r6 = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    fr4 = param_1;
    (void)r0; (void)r6; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c03bf16  mov r4,r6 */
    /* 8c03bf18  fmov.s @r5+,fr10 */
    fr10 = rdf32(param_3);
    param_3 += 4u;
    /* 8c03bf1a  fmov.s @r6+,fr7 */
    fr7 = rdf32(param_2);
    r6 = param_2 + 4u;
    /* 8c03bf1c  fmov.s @r5+,fr9 */
    fr9 = rdf32(param_3);
    param_3 += 4u;
    /* 8c03bf1e  fmov.s @r6+,fr8 */
    fr8 = rdf32(r6);
    r6 += 4u;
    /* 8c03bf20  fmov.s @r5,fr5 */
    fr5 = rdf32(param_3);
    /* 8c03bf22  fmov.s @r6,fr6 */
    fr6 = rdf32(r6);
    /* 8c03bf24  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c03bf26  fmac fr0,fr9,fr8 */
    fr8 = sh4_fmac(fr0, fr9, fr8);
    /* 8c03bf28  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c03bf2a  fmac fr0,fr10,fr7 */
    fr7 = sh4_fmac(fr0, fr10, fr7);
    /* 8c03bf2c  fmov.s fr6,@r6 */
    wrf32(r6, fr6);
    /* 8c03bf2e  fmov.s fr8,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr8);
    /* 8c03bf30  fmov.s fr7,@r4 */
    wrf32(param_2, fr7);
    /* 8c03bf32  rts; 8c03bf34  mov r4,r0 */
    r0 = param_2;
    return r0;
}
