#include "tc_rt.h"

u32 fn_8c0133e0(f32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r6 = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    fr4 = param_1;
    (void)r0; (void)r6; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c0133e0  mov r4,r6 */
    /* 8c0133e2  fmov.s @r5+,fr10 */
    fr10 = rdf32(param_3);
    param_3 += 4u;
    /* 8c0133e4  fmov.s @r6+,fr7 */
    fr7 = rdf32(param_2);
    r6 = param_2 + 4u;
    /* 8c0133e6  fmov.s @r5+,fr9 */
    fr9 = rdf32(param_3);
    param_3 += 4u;
    /* 8c0133e8  fmov.s @r6+,fr8 */
    fr8 = rdf32(r6);
    r6 += 4u;
    /* 8c0133ea  fmov.s @r5,fr5 */
    fr5 = rdf32(param_3);
    /* 8c0133ec  fmov.s @r6,fr6 */
    fr6 = rdf32(r6);
    /* 8c0133ee  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c0133f0  fmac fr0,fr9,fr8 */
    fr8 = sh4_fmac(fr0, fr9, fr8);
    /* 8c0133f2  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c0133f4  fmac fr0,fr10,fr7 */
    fr7 = sh4_fmac(fr0, fr10, fr7);
    /* 8c0133f6  fmov.s fr6,@r6 */
    wrf32(r6, fr6);
    /* 8c0133f8  fmov.s fr8,@-r6 */
    r6 -= 4u;
    wrf32(r6, fr8);
    /* 8c0133fa  fmov.s fr7,@r4 */
    wrf32(param_2, fr7);
    /* 8c0133fc  rts; 8c0133fe  mov r4,r0 */
    r0 = param_2;
    return r0;
}
