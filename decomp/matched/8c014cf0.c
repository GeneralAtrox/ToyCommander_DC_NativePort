#include "tc_rt.h"

u32 fn_8c014cf0(u32 param_1, u32 param_2, u32 param_3)
{
    u32 r0 = 0, r7 = 0;
    f32 fr2 = 0.0f, fr3 = 0.0f, fr4 = 0.0f, fr5 = 0.0f, fr6 = 0.0f, fr7 = 0.0f, fr8 = 0.0f;
    (void)r0; (void)r7; (void)fr2; (void)fr3; (void)fr4; (void)fr5; (void)fr6; (void)fr7; (void)fr8;
    /* 8c014cf0  fmov.s @r5+,fr8 */
    fr8 = rdf32(param_2);
    param_2 += 4u;
    /* 8c014cf2  mov r4,r7 */
    /* 8c014cf4  fmov.s @r6+,fr6 */
    fr6 = rdf32(param_3);
    param_3 += 4u;
    /* 8c014cf6  add #4,r7 */
    r7 = param_1 + 4u;
    /* 8c014cf8  fmov.s @r5,fr5 */
    fr5 = rdf32(param_2);
    /* 8c014cfa  fmov fr8,fr3 */
    /* 8c014cfc  fmul fr6,fr3 */
    fr3 = fr8 * fr6;
    /* 8c014cfe  fmov fr5,fr2 */
    fr2 = fr5;
    /* 8c014d00  fmul fr6,fr5 */
    fr5 = fr5 * fr6;
    /* 8c014d02  fmov.s @r6,fr4 */
    fr4 = rdf32(param_3);
    /* 8c014d04  fmul fr4,fr2 */
    fr2 = fr2 * fr4;
    /* 8c014d06  fmov fr4,fr0 */
    /* 8c014d08  fmac fr0,fr8,fr5 */
    fr5 = sh4_fmac(fr4, fr8, fr5);
    /* 8c014d0a  fmov fr3,fr7 */
    /* 8c014d0c  fsub fr2,fr7 */
    fr7 = fr3 - fr2;
    /* 8c014d0e  fmov fr5,fr4 */
    fr4 = fr5;
    /* 8c014d10  fmov.s fr7,@r4 */
    wrf32(param_1, fr7);
    /* 8c014d12  fmov.s fr4,@r7 */
    wrf32(r7, fr4);
    /* 8c014d14  rts; 8c014d16  mov r4,r0 */
    r0 = param_1;
    return r0;
}
