#include "tc_rt.h"

void fn_8c03c864(s32 param_r4, s32 param_r5, f32 param_fr6, f32 param_fr7, f32 param_fr8)
{
    u32 a = (u32)param_r4;
    u32 b = (u32)param_r5;
    u32 base;
    u32 z;
    u32 sel;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;

    fr3 = rdf32(0x8c03c998);
    base = rd32(a + 0x34);
    fr4 = rdf32(a + 0xd8);
    fr5 = rdf32(0x8c03c99c);
    z = base + rd32(base + 4);
    sel = rd8(z);
    fr4 = fr4 * fr3;

    fr6 = param_fr6;
    fr7 = param_fr7;
    fr8 = param_fr8;
    if (sel == 0) {
        fr8 = rdf32(z + 0x44);
        fr7 = rdf32(z + 0x48);
        fr8 = fr8 * fr5;
        fr6 = rdf32(z + 0x4c);
        fr7 = fr7 * fr5;
        fr6 = fr6 * fr5;
    } else if (sel == 1) {
        fr6 = rdf32(z + 0x10);
        fr6 = fr6 * fr5;
        fr8 = fr6;
        fr7 = fr6;
    }

    fr5 = fr8;
    fr5 = fr5 * fr8;
    fr0 = fr7;
    fr3 = fr5;
    fr3 = fr0 * fr7 + fr3;
    fr2 = rdf32(b + 0x2d4);
    fr0 = fr6;
    fr5 = fr0 * fr6 + fr5;
    fr2 = fr2 * fr3;
    fr2 = fr2 * fr4;
    wrf32(a + 0x128, fr2);
    fr3 = rdf32(b + 0x2d8);
    fr3 = fr3 * fr5;
    fr3 = fr3 * fr4;
    wrf32(a + 0x12c, fr3);
    fr5 = rdf32(0x8c03c9a0);
    fr3 = fr4;
    fr3 = fr3 * fr5;
    wrf32(a + 0x124, fr3);
    fr3 = rdf32(b + 0x2dc);
    fr3 = fr3 * fr4;
    fr3 = fr3 * fr5;
    wrf32(a + 0x130, fr3);
    fr3 = rdf32(b + 0x2e0);
    fr3 = fr3 * fr4;
    fr3 = fr3 * fr5;
    wrf32(a + 0x138, fr3);
    fr3 = rdf32(a + 0x138);
    fr2 = rdf32(a + 0x130);
    fr2 = fr2 + fr3;
    fr3 = rdf32(0x8c03c9a4);
    fr2 = fr2 * fr3;
    wrf32(a + 0x134, fr2);
    fr2 = rdf32(b + 0x2e4);
    fr2 = fr2 * fr4;
    fr2 = fr2 * fr5;
    wrf32(a + 0x13c, fr2);
    fr2 = fr4;
    fr2 = fr2 * fr4;
    fr1 = rdf32(a + 0x124);
    fr2 = fr2 * fr1;
    fr1 = rdf32(0x8c03c9a8);
    fr0 = rdf32(a + 0x134);
    fr2 = fr2 * fr1;
    fr2 = -fr2;
    fr2 = fr2 / fr0;
    wrf32(a + 0x120, fr2);
    wr32(a + 0xe0, 0x8c03c822);
    wr32(a + 0xe4, 0);
}
