#include "tc_rt.h"

f32 fn_8c062dc4(u32 param_r4)
{
    u32 r4 = param_r4;
    f32 fr3 = rdf32(r4 + 0x0);
    f32 saved_a0 = fr3;                    /* fmov.s fr3,@r15 (stack temp, reloaded below) */
    f32 fr5 = rdf32(r4 + 0x10);
    f32 fr9 = rdf32(r4 + 0x20);
    f32 fr8 = rdf32(r4 + 0xc);
    f32 fr11 = rdf32(r4 + 0x1c);
    f32 fr2 = fr8;                         /* fmov fr8,fr2 */
    fr3 = fr3 * fr5;                       /* fmul fr5,fr3 */
    fr2 = fr2 * fr11;                      /* fmul fr11,fr2 */
    f32 fr6 = rdf32(r4 + 0x8);
    f32 fr0 = fr9;                         /* fmov fr9,fr0 */
    f32 fr4 = rdf32(r4 + 0x18);
    f32 fr7 = rdf32(r4 + 0x4);
    fr2 = fr2 * fr6;                       /* fmul fr6,fr2 */
    f32 fr1 = fr4;                         /* fmov fr4,fr1 */
    fr1 = fr1 * fr7;                       /* fmul fr7,fr1 */
    f32 fr10 = rdf32(r4 + 0x14);
    fr2 = fr2 + fr0 * fr3;                 /* fmac fr0,fr3,fr2 */
    fr3 = fr4;                             /* fmov fr4,fr3 */
    fr3 = fr3 * fr5;                       /* fmul fr5,fr3 */
    fr0 = fr10;                            /* fmov fr10,fr0 */
    fr2 = fr2 + fr0 * fr1;                 /* fmac fr0,fr1,fr2 */
    fr3 = fr3 * fr6;                       /* fmul fr6,fr3 */
    fr2 = fr2 - fr3;                       /* fsub fr3,fr2 */
    fr1 = fr7;                             /* fmov fr7,fr1 */
    fr1 = fr1 * fr8;                       /* fmul fr8,fr1 */
    fr3 = fr10;                            /* fmov fr10,fr3 */
    fr3 = fr3 * fr11;                      /* fmul fr11,fr3 */
    fr1 = fr1 * fr9;                       /* fmul fr9,fr1 */
    fr2 = fr2 - fr1;                       /* fsub fr1,fr2 */
    fr1 = saved_a0;                        /* fmov.s @r15,fr1 */
    fr3 = fr3 * fr1;                       /* fmul fr1,fr3 */
    fr0 = fr2;                             /* fmov fr2,fr0 */
    fr0 = fr0 - fr3;                       /* fsub fr3,fr0 */
    return fr0;
}
