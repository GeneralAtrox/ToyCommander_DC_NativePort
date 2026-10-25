#include "tc_rt.h"

u32 fn_8c092514(f32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r0 = 0, r7 = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    fr4 = param_1;
    (void)r0; (void)r7; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c092514  fmov.s @r5+,fr9 */
    fr9 = rdf32(param_3);
    param_3 += 4u;
    /* 8c092516  mov r4,r7 */
    /* 8c092518  fmov.s @r6+,fr7 */
    fr7 = rdf32(param_4);
    param_4 += 4u;
    /* 8c09251a  add #8,r7 */
    r7 = param_2 + 8u;
    /* 8c09251c  fmov.s @r5+,fr10 */
    fr10 = rdf32(param_3);
    param_3 += 4u;
    /* 8c09251e  fmov.s @r6+,fr8 */
    fr8 = rdf32(param_4);
    param_4 += 4u;
    /* 8c092520  fmov.s @r5,fr6 */
    fr6 = rdf32(param_3);
    /* 8c092522  fmov.s @r6,fr5 */
    fr5 = rdf32(param_4);
    /* 8c092524  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c092526  fmac fr0,fr8,fr10 */
    fr10 = sh4_fmac(fr0, fr8, fr10);
    /* 8c092528  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c09252a  fmac fr0,fr7,fr9 */
    fr9 = sh4_fmac(fr0, fr7, fr9);
    /* 8c09252c  fmov.s fr6,@r7 */
    wrf32(r7, fr6);
    /* 8c09252e  fmov.s fr10,@-r7 */
    r7 -= 4u;
    wrf32(r7, fr10);
    /* 8c092530  fmov.s fr9,@r4 */
    wrf32(param_2, fr9);
    /* 8c092532  rts; 8c092534  mov r4,r0 */
    r0 = param_2;
    return r0;
}
