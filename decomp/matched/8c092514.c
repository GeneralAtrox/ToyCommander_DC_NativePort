#include "tc_rt.h"

u32 fn_8c092514(f32 param_1, u32 param_2, u32 param_3, u32 param_4)
{
    u32 r5 = param_3;
    u32 r6 = param_4;
    u32 r7;
    f32 fr0;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;

    /* 8c092514 fmov.s @r5+,fr9 */
    fr9 = rdf32(r5);
    r5 += 4;
    /* 8c092516 mov r4,r7 */
    r7 = param_2;
    /* 8c092518 fmov.s @r6+,fr7 */
    fr7 = rdf32(r6);
    r6 += 4;
    /* 8c09251a add #0x8,r7 */
    r7 += 8;
    /* 8c09251c fmov.s @r5+,fr10 */
    fr10 = rdf32(r5);
    r5 += 4;
    /* 8c09251e fmov.s @r6+,fr8 */
    fr8 = rdf32(r6);
    r6 += 4;
    /* 8c092520 fmov.s @r5,fr6 */
    fr6 = rdf32(r5);
    /* 8c092522 fmov.s @r6,fr5 */
    fr5 = rdf32(r6);
    /* 8c092524 fmov fr4,fr0 */
    fr0 = param_1;
    /* 8c092526 fmac fr0,fr8,fr10 */
    fr10 = fr0 * fr8 + fr10;
    /* 8c092528 fmac fr0,fr5,fr6 */
    fr6 = fr0 * fr5 + fr6;
    /* 8c09252a fmac fr0,fr7,fr9 */
    fr9 = fr0 * fr7 + fr9;
    /* 8c09252c fmov.s fr6,@r7 */
    wrf32(r7, fr6);
    /* 8c09252e fmov.s fr10,@-r7 */
    r7 -= 4;
    wrf32(r7, fr10);
    /* 8c092530 fmov.s fr9,@r4 */
    wrf32(param_2, fr9);
    /* 8c092532 rts ; 8c092534 mov r4,r0 */
    return param_2;
}
