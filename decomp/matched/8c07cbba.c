#include "tc_rt.h"

f32 fn_8c07cbba(s32 param_r4, u32 param_r5, s32 param_r6, s32 param_r7, s32 param_5, s32 param_6)
{
    u32 r1 = 0x8c0fc5dcu;
    u32 r4 = (u32)param_r4;
    u32 r5 = param_r5;
    f32 fr0, fr2, fr3, fr4, fr5;

    fr5 = rdf32(0x8c07cc9cu);
    fr3 = (f32)param_r6;
    fr4 = 1.0f;
    fr4 = fr4 + fr4;
    fr0 = rdf32(r1 + 0x81cu);
    fr2 = rdf32(r4 + 0x3cu);
    fr3 = fr3 * fr0;
    fr0 = fr4;
    fr2 = fr2 + fr0 * fr3;
    fr3 = (f32)param_r7;
    fr2 = fr2 + fr5;
    wrf32(r5, fr2);
    fr0 = rdf32(r1 + 0x820u);
    fr2 = rdf32(r4 + 0x40u);
    fr3 = fr3 * fr0;
    fr0 = fr4;
    fr2 = fr2 + fr0 * fr3;
    fr2 = fr2 + fr5;
    wrf32(r5 + 4u, fr2);

    fr3 = (f32)param_5;
    fr0 = rdf32(r1 + 0x81cu);
    fr2 = rdf32(r5);
    fr3 = fr3 * fr0;
    fr0 = fr4;
    fr2 = fr2 + fr0 * fr3;
    wrf32(r5 + 8u, fr2);

    fr0 = rdf32(r1 + 0x820u);
    fr2 = rdf32(r5 + 4u);
    fr3 = (f32)param_6;
    fr3 = fr3 * fr0;
    fr0 = fr4;
    fr2 = fr2 + fr0 * fr3;
    wrf32(r5 + 0xcu, fr2);

    return fr0;
}
