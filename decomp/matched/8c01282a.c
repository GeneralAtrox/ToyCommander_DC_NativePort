#include "tc_rt.h"

u32 fn_8c01282a(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 r0 = 0, r7 = 0;
    f32 fr0 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f, fr9 = 0.0f, fr10 = 0.0f;
    fr4 = param_fr4;
    (void)r0; (void)r7; (void)fr0; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8; (void)fr9; (void)fr10;
    /* 8c01282a  fmov.s @r5+,fr9 */
    fr9 = rdf32(param_r5);
    param_r5 += 4u;
    /* 8c01282c  mov r4,r7 */
    /* 8c01282e  fmov.s @r6+,fr7 */
    fr7 = rdf32(param_r6);
    param_r6 += 4u;
    /* 8c012830  add #8,r7 */
    r7 = param_r4 + 8u;
    /* 8c012832  fmov.s @r5+,fr10 */
    fr10 = rdf32(param_r5);
    param_r5 += 4u;
    /* 8c012834  fmov.s @r6+,fr8 */
    fr8 = rdf32(param_r6);
    param_r6 += 4u;
    /* 8c012836  fsub fr9,fr7 */
    fr7 = fr7 - fr9;
    /* 8c012838  fmov.s @r5,fr6 */
    fr6 = rdf32(param_r5);
    /* 8c01283a  fmov.s @r6,fr5 */
    fr5 = rdf32(param_r6);
    /* 8c01283c  fsub fr10,fr8 */
    fr8 = fr8 - fr10;
    /* 8c01283e  fmov fr4,fr0 */
    fr0 = fr4;
    /* 8c012840  fsub fr6,fr5 */
    fr5 = fr5 - fr6;
    /* 8c012842  fmac fr0,fr7,fr9 */
    fr9 = sh4_fmac(fr0, fr7, fr9);
    /* 8c012844  fmac fr0,fr8,fr10 */
    fr10 = sh4_fmac(fr0, fr8, fr10);
    /* 8c012846  fmac fr0,fr5,fr6 */
    fr6 = sh4_fmac(fr0, fr5, fr6);
    /* 8c012848  fmov.s fr6,@r7 */
    wrf32(r7, fr6);
    /* 8c01284a  fmov.s fr10,@-r7 */
    r7 -= 4u;
    wrf32(r7, fr10);
    /* 8c01284c  fmov.s fr9,@r4 */
    wrf32(param_r4, fr9);
    /* 8c01284e  rts; 8c012850  mov r4,r0 */
    r0 = param_r4;
    return r0;
}
