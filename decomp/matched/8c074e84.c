#include "tc_rt.h"

void fn_8c074e84(s32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4)
{
    u32 p = (u32)param_r4;
    u32 a = param_r5;
    u32 b = param_r6;
    f32 k = param_fr4;
    f32 fr4, fr5, fr6, fr7, fr8, fr9, fr10;

    /* mov r6,r3 (b+0x18); mov.l r3,@r15 with r15 = 0x8cffdff8 */
    wr32(0x8cffdff8u, b + 0x18u);
    fr8 = rdf32(a + 0x18u);
    fr7 = rdf32(b + 0x18u);
    fr6 = rdf32(a + 0x1cu);
    fr7 = fr7 - fr8;
    fr5 = rdf32(b + 0x1cu);
    fr5 = fr5 - fr6;
    fr8 = k * fr7 + fr8;
    fr6 = k * fr5 + fr6;
    wrf32(p + 0x10u, fr8);
    wrf32(p + 0x14u, fr6);
    /* mov.l r2,@r15 with r2 = b+0x0c */
    wr32(0x8cffdff8u, b + 0x0cu);

    /* block 2 */
    fr10 = rdf32(a + 0x0cu);
    fr7 = rdf32(b + 0x0cu);
    fr9 = rdf32(a + 0x10u);
    fr8 = rdf32(b + 0x10u);
    fr6 = rdf32(a + 0x14u);
    fr5 = rdf32(b + 0x14u);
    fr7 = fr7 - fr10;
    fr8 = fr8 - fr9;
    fr5 = fr5 - fr6;
    fr10 = k * fr7 + fr10;
    fr9 = k * fr8 + fr9;
    fr6 = k * fr5 + fr6;
    wrf32(p + 0x2cu, fr6);
    wrf32(p + 0x28u, fr9);
    wrf32(p + 0x24u, fr10);

    /* block 3 */
    fr9 = rdf32(a + 0x00u);
    fr6 = rdf32(b + 0x00u);
    fr8 = rdf32(a + 0x04u);
    fr7 = rdf32(b + 0x04u);
    fr5 = rdf32(a + 0x08u);
    fr4 = rdf32(b + 0x08u);
    fr6 = fr6 - fr9;
    fr7 = fr7 - fr8;
    fr4 = fr4 - fr5;
    fr9 = k * fr6 + fr9;
    fr5 = k * fr4 + fr5;
    fr8 = k * fr7 + fr8;
    wrf32(p + 0x3cu, fr5);
    wrf32(p + 0x38u, fr8);
    wrf32(p + 0x34u, fr9);
}
