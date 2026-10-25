#include "tc_rt.h"

u32 fn_8c042362(f32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r0 = 0, r7 = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    fr4 = param_1;
    (void)r0; (void)r7; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c042362  fmov.s @r5+,fr9 */
    fr9 = rdf32(param_3);
    param_3 += 4u;
    /* 8c042364  mov r4,r7 */
    /* 8c042366  fmov.s @r6+,fr7 */
    fr7 = rdf32(param_4);
    param_4 += 4u;
    /* 8c042368  add #8,r7 */
    r7 = param_2 + 8u;
    /* 8c04236a  fmov.s @r5+,fr10 */
    fr10 = rdf32(param_3);
    param_3 += 4u;
    /* 8c04236c  fmov.s @r6+,fr8 */
    fr8 = rdf32(param_4);
    param_4 += 4u;
    /* 8c04236e  fmov.s @r5,fr6 */
    fr6 = rdf32(param_3);
    /* 8c042370  fmov.s @r6,fr5 */
    fr5 = rdf32(param_4);
    /* 8c042372  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c042374  fmac fr0,fr8,fr10 */
    fr10 = sh4_fmac(fr0, fr8, fr10);
    /* 8c042376  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c042378  fmac fr0,fr7,fr9 */
    fr9 = sh4_fmac(fr0, fr7, fr9);
    /* 8c04237a  fmov.s fr6,@r7 */
    wrf32(r7, fr6);
    /* 8c04237c  fmov.s fr10,@-r7 */
    r7 -= 4u;
    wrf32(r7, fr10);
    /* 8c04237e  fmov.s fr9,@r4 */
    wrf32(param_2, fr9);
    /* 8c042380  rts; 8c042382  mov r4,r0 */
    r0 = param_2;
    return r0;
}
