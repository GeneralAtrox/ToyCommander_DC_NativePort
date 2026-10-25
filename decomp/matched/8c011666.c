#include "tc_rt.h"

u32 fn_8c011666(f32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r6 = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    fr4 = param_1;
    (void)r0; (void)r6; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c011666  mov r4,r6 */
    /* 8c011668  fmov.s @r5+,fr10 */
    fr10 = rdf32(param_3);
    param_3 += 4u;
    /* 8c01166a  fmov.s @r6+,fr7 */
    fr7 = rdf32(param_2);
    r6 = param_2 + 4u;
    /* 8c01166c  fmov.s @r5+,fr9 */
    fr9 = rdf32(param_3);
    param_3 += 4u;
    /* 8c01166e  fmov.s @r6+,fr8 */
    fr8 = rdf32(r6);
    r6 += 4u;
    /* 8c011670  fmov.s @r5,fr5 */
    fr5 = rdf32(param_3);
    /* 8c011672  fmov.s @r6,fr6 */
    fr6 = rdf32(r6);
    /* 8c011674  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c011676  fmac fr0,fr9,fr8 */
    fr8 = sh4_fmac(fr0, fr9, fr8);
    /* 8c011678  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c01167a  fmac fr0,fr10,fr7 */
    fr7 = sh4_fmac(fr0, fr10, fr7);
    /* 8c01167c  fmov.s fr6,@r6 */
    wrf32(r6, fr6);
    /* 8c01167e  fmov.s fr8,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr8);
    /* 8c011680  fmov.s fr7,@r4 */
    wrf32(param_2, fr7);
    /* 8c011682  rts; 8c011684  mov r4,r0 */
    r0 = param_2;
    return r0;
}
