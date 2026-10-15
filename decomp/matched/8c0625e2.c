#include "tc_rt.h"

u32 fn_8c0625e2(u32 param_1, u32 param_2)
{
    u32 dst = param_1;
    u32 src = param_2;
    f32 fr4;
    f32 fr5;
    f32 fr6;

    /* group 1: read src[0..2], negate, store dst[0], dst[1], dst[2] (in reverse order) */
    fr6 = rdf32(src);
    fr5 = rdf32(src + 4);
    fr4 = rdf32(src + 8);
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = -fr4;
    wrf32(dst + 8, fr4);
    wrf32(dst + 4, fr5);
    wrf32(dst, fr6);

    /* group 2: read src[3..5], negate, store dst[3..5] (in reverse order) */
    fr6 = rdf32(src + 12);
    fr5 = rdf32(src + 16);
    fr6 = -fr6;
    fr4 = rdf32(src + 20);
    fr5 = -fr5;
    fr4 = -fr4;
    wrf32(dst + 20, fr4);
    wrf32(dst + 16, fr5);
    wrf32(dst + 12, fr6);

    /* group 3: read src[6..8], negate, store dst[6..8] (in reverse order) */
    fr6 = rdf32(src + 24);
    fr5 = rdf32(src + 28);
    fr4 = rdf32(src + 32);
    fr6 = -fr6;
    fr5 = -fr5;
    fr4 = -fr4;
    wrf32(dst + 32, fr4);
    wrf32(dst + 28, fr5);
    wrf32(dst + 24, fr6);

    return dst;
}
