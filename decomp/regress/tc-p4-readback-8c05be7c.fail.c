#include "tc_rt.h"

void fn_8c05be7c(s32 param_r4, u32 param_r5, s32 param_r6, f32 param_fr4)
{
    u32 i;
    u32 row;
    u32 src;
    u32 dst;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;

    for (i = 0; i < 16; i++) {
        /* 12 bytes (3 floats) per row: row = i * 12 */
        row = ((i << 1) + i) << 2;
        src = (u32)param_r6 + row;
        dst = (u32)param_r4 + row;

        /* scale the source row by fr4 and store it to dst */
        fr8 = param_fr4;
        fr6 = rdf32(src);
        fr7 = rdf32(src + 4);
        fr6 = fr6 * fr8;
        fr5 = rdf32(src + 8);
        fr7 = fr7 * fr8;
        /* broken control: the third element is stored unscaled */
        wrf32(dst + 8, fr5);
        wrf32(dst + 4, fr7);
        wrf32(dst, fr6);

        /* add the r5 row to dst, element by element */
        fr9 = rdf32(param_r5);
        fr6 = rdf32(dst);
        fr10 = rdf32(param_r5 + 4);
        fr7 = rdf32(dst + 4);
        fr6 = fr6 + fr9;
        fr5 = rdf32(param_r5 + 8);
        fr8 = rdf32(dst + 8);
        fr7 = fr7 + fr10;
        fr8 = fr8 + fr5;
        wrf32(dst + 8, fr8);
        wrf32(dst + 4, fr7);
        wrf32(dst, fr6);
    }
}
