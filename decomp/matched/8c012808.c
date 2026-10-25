#include "tc_rt.h"

u32 fn_8c012808(f32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r0 = 0, r7 = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    fr4 = param_1;
    (void)r0; (void)r7; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c012808  fmov.s @r5+,fr9 */
    fr9 = rdf32(param_3);
    param_3 += 4u;
    /* 8c01280a  mov r4,r7 */
    /* 8c01280c  fmov.s @r6+,fr7 */
    fr7 = rdf32(param_4);
    param_4 += 4u;
    /* 8c01280e  add #8,r7 */
    r7 = param_2 + 8u;
    /* 8c012810  fmov.s @r5+,fr10 */
    fr10 = rdf32(param_3);
    param_3 += 4u;
    /* 8c012812  fmov.s @r6+,fr8 */
    fr8 = rdf32(param_4);
    param_4 += 4u;
    /* 8c012814  fmov.s @r5,fr6 */
    fr6 = rdf32(param_3);
    /* 8c012816  fmov.s @r6,fr5 */
    fr5 = rdf32(param_4);
    /* 8c012818  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c01281a  fmac fr0,fr8,fr10 */
    fr10 = sh4_fmac(fr0, fr8, fr10);
    /* 8c01281c  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c01281e  fmac fr0,fr7,fr9 */
    fr9 = sh4_fmac(fr0, fr7, fr9);
    /* 8c012820  fmov.s fr6,@r7 */
    wrf32(r7, fr6);
    /* 8c012822  fmov.s fr10,@-r7 */
    r7 -= 4u;
    wrf32(r7, fr10);
    /* 8c012824  fmov.s fr9,@r4 */
    wrf32(param_2, fr9);
    /* 8c012826  rts; 8c012828  mov r4,r0 */
    r0 = param_2;
    return r0;
}
