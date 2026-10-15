#include "tc_rt.h"

void fn_8c05be7c(s32 param_r4, u32 param_r5, s32 param_r6, f32 param_fr4)
{
    u32 i;
    u32 off;
    u32 p;
    u32 q;
    f32 a0;
    f32 a1;
    f32 a2;
    f32 b0;
    f32 b1;
    f32 b2;
    f32 c0;
    f32 c1;
    f32 c2;

    for (i = 0; i < 16; i = i + 1) {
        off = i * 12;
        p = (u32)param_r4 + off;
        q = (u32)param_r6 + off;

        a0 = rdf32(q);
        a1 = rdf32(q + 4);
        a2 = rdf32(q + 8);
        c2 = a2 * param_fr4;
        c1 = a1 * param_fr4;
        c0 = a0 * param_fr4;
        wrf32(p + 8, c2);
        wrf32(p + 4, c1);
        wrf32(p, c0);

        b0 = rdf32(param_r5);
        b1 = rdf32(param_r5 + 4);
        c0 = c0 + b0;
        b2 = rdf32(param_r5 + 8);
        c1 = c1 + b1;
        c2 = c2 + b2;
        wrf32(p + 8, c2);
        wrf32(p + 4, c1);
        wrf32(p, c0);
    }
}
